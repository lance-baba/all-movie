"""Generate Mandarin dialogue takes with the official Qwen CustomVoice presets."""
import argparse
import json
import os
from pathlib import Path

MODEL = "Qwen/Qwen3-TTS-12Hz-1.7B-CustomVoice"
PREFIX = "标准普通话，发音自然清晰，声调准确，口音中性，不加儿化音。"
HISTORIC = {"sofa": "标准普通话，生活喜剧里邻里间随口说话的口吻，清晰自然，正常语速，",
            "scallion": "普通话，生活化口语，语速稍快，"}
ROLES = {"Dylan": "年轻丈夫，嘴硬，一本正经地说，别刻意搞笑。",
         "Serena": "妻子，接话自然，轻快自信，带点忍着的笑。",
         "Vivian": "邻居，爽朗亲切，像跟熟人商量。"}
STYLES = {"sofa": (0.69, 0.78, 75), "scallion": (0.73, 0.80, 64)}


def use_mandarin(model, speakers):
    """Keep speaker embeddings and disable Qwen 0.1.1's language override in memory."""
    config = model.model.config.talker_config
    dialects = getattr(config, "spk_is_dialect", None)
    if not isinstance(dialects, dict) or "chinese" not in config.codec_language_id:
        raise RuntimeError("当前模型没有已验证的中文配置，请核对 Qwen3-TTS CustomVoice 版本")
    names = {s.lower() for s in speakers}
    if not names.issubset(dialects):
        raise RuntimeError("模型缺少所选角色的口音设置")
    previous = {name: dialects[name] for name in sorted(names)}
    config.spk_is_dialect = {**dialects, **dict.fromkeys(names, False)}
    return previous


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("script", type=Path)
    p.add_argument("--out", type=Path, required=True)
    p.add_argument("--model", default=os.getenv("QWEN_DIR") or MODEL)
    p.add_argument("--seeds", nargs="+", type=int, default=[7244])
    p.add_argument("--style", choices=STYLES, default="sofa")
    p.add_argument("--device", choices=["cpu", "cuda"], default="cpu")
    p.add_argument("--dry-run", action="store_true")
    p.add_argument("--legacy-accent", action="store_true",
                   help="仅复拍旧片时沿用模型默认口音与旧指令")
    a = p.parse_args()
    rows = json.loads(a.script.read_text(encoding="utf-8"))
    if not isinstance(rows, list) or not rows:
        p.error("需要非空的 JSON 数组")
    if len(set(a.seeds)) != len(a.seeds) or any(not 0 <= s < 2**32 for s in a.seeds):
        p.error("种子必须为不重复的 32 位无符号整数")
    t, st, limit = STYLES[a.style]
    prefix = HISTORIC[a.style] if a.legacy_accent else PREFIX
    if not a.legacy_accent and a.style == "scallion":
        prefix += "语速稍快。"
    plan = []
    for i, row in enumerate(rows):
        if not isinstance(row, dict) or row.get("speaker") not in tuple(ROLES):
            p.error(f"第 {i+1} 句需指定 Dylan、Serena 或 Vivian")
        speaker = row["speaker"]
        text = row.get("text")
        note = row.get("direction", ROLES[speaker])
        if not all(isinstance(x, str) and x.strip() for x in (text, note)):
            p.error(f"第 {i+1} 句台词或表演要求为空")
        for seed in a.seeds:
            plan.append(dict(file=f"{i:02}_{speaker}_{seed}.wav", seed=seed,
                             accent="legacy" if a.legacy_accent else "mandarin",
                             args=dict(text=text, language="Chinese", speaker=speaker,
                                       instruct=prefix+note, temperature=t,
                                       subtalker_temperature=st, max_new_tokens=limit)))
    if a.dry_run:
        print(json.dumps(plan, ensure_ascii=False, indent=2))
        return
    a.out.mkdir(parents=True, exist_ok=False)
    import soundfile as sf
    import torch
    from qwen_tts import Qwen3TTSModel
    torch.set_num_threads(4)
    dtype = torch.bfloat16
    if a.device == "cuda" and not torch.cuda.is_bf16_supported():
        dtype = torch.float16
    model = Qwen3TTSModel.from_pretrained(a.model, device_map=a.device,
                                          dtype=dtype, attn_implementation="sdpa")
    previous = None
    if not a.legacy_accent:
        previous = use_mandarin(model, [row["speaker"] for row in rows])
    for job in plan:
        torch.manual_seed(job["seed"])
        waves, sr = model.generate_custom_voice(**job["args"])
        path = a.out / job["file"]
        sf.write(path, waves[0], sr, subtype="PCM_16")
        job.update(seconds=round(len(waves[0])/sr, 3), sample_rate=sr)
        print(path, job["seconds"], flush=True)
    report = dict(model=a.model, style=a.style, device=a.device, original_dialects=previous, takes=plan)
    (a.out/"takes.json").write_text(json.dumps(report, ensure_ascii=False, indent=2),
                                    encoding="utf-8")


if __name__ == "__main__":
    main()
