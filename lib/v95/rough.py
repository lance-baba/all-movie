"""Frame-accurate, 24 fps reference edits from rendered clips. No new 3D frames."""
import json
from pathlib import Path
import subprocess as sp
from common import need, read, save, sha


def probe(path):
    result=sp.check_output(["ffprobe","-v","error","-show_streams","-of","json",path])
    streams=json.loads(result)["streams"]
    video=next((s for s in streams if s["codec_type"]=="video"),None)
    need(video and video["avg_frame_rate"]=="24/1" and video["r_frame_rate"]=="24/1",
         "expected 24 fps video")
    return int(video["nb_frames"]),any(s["codec_type"]=="audio" for s in streams)


def assemble(edl,media,output):
    plan=read(edl)
    need(plan["shots"] and not output.exists(),"provide shots and an unused output")
    command=["ffmpeg","-nostdin","-v","error","-n"]
    filters=[]
    total=0
    timeline=[]
    media=media.resolve()
    for i,item in enumerate(plan["shots"]):
        source=item["file"]
        path=(media/source).resolve()
        need(media in path.parents and sha(path)==plan["sources"][source],"changed clip "+source)
        frames,sound=probe(path)
        start,end=item["in"],item["out"]
        need(type(start) is type(end) is int and 0<=start<end<=frames and item["cue"].strip(),
             "invalid range or missing edit cue")
        command+=["-i",path]
        filters.append(f"[{i}:v:0]trim=start_frame={start}:end_frame={end},setpts=PTS-STARTPTS,"
                       "scale=960:480:force_original_aspect_ratio=decrease:force_divisible_by=2,"
                       f"pad=960:480:(ow-iw)/2:(oh-ih)/2,setsar=1[v{i}]")
        audio=(f"[{i}:a:0]aresample=48000,aformat=channel_layouts=stereo,apad"
               if sound else "anullsrc=r=48000:cl=stereo")
        filters.append(f"{audio},atrim=start_sample={start*2000}:end_sample={end*2000},"
                       f"asetpts=PTS-STARTPTS[a{i}]")
        timeline.append({**item,"first":total,"sound":sound})
        total+=end-start
    streams="".join(f"[v{i}][a{i}]" for i in range(len(timeline)))
    filters.append(f"{streams}concat=n={len(timeline)}:v=1:a=1[cut][a];[cut]settb=1/24,setpts=N[v]")
    output.mkdir(parents=True)
    target=output/"rough.mp4"
    sp.run(command+["-filter_complex",";".join(filters),"-map","[v]","-map","[a]",
           "-r","24","-fps_mode","cfr","-c:v","libx264","-threads","3","-preset","veryfast","-crf","21","-pix_fmt","yuv420p",
           "-c:a","aac","-movflags","+faststart",target],check=True)
    need(probe(target)==(total,True),"duration or audio mismatch")
    sp.run(["ffmpeg","-nostdin","-xerror","-v","error","-i",target,"-f","null","-"],check=True)
    save(output/"rough.json",dict(edl=sha(edl),video=sha(target),fps=24,frames=total,
                                  shots=timeline,speed=None,observations=""))
    print("Decoded",total,"frames. 1x review pending:",target)
