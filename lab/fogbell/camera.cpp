// Keep the global weather clock independent of the per-shot motion path.
// Caller supplies the actual cut and camera IDs in profile.json.
struct Exposure {
 Rig cam;
 float seconds,source,reply,skyFlash;
};
Exposure atFrame(int index,int lo,int hi,int camera){
 float t=(index+.5f)/24;
 weather(t);
 return {shot(camera,(index-lo+.5f)/(hi-lo+1)),t,blink[0],blink[1],flash};
}
