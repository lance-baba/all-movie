set -eu
# Export unscaled crops of the same time and coordinates, without subtitles.
mkdir -p "$B/rows"
ffmpeg -v error -y -i ../tile-motion-720/film.mp4 -vf 'select=eq(n\,319),crop=460:240:140:740' -frames:v 1 "$B/rows/original.png"
row(){
 convert "$1" -crop 460x240+140+740 +repage "$B/rows/$2.png"
}
row "$B/raw.ppm" raw
for n in 8 16 32 128;do row "$B/test$n/319.ppm" "$n";done
panel(){
 convert "$B/rows/$1.png" -background '#161b22' -gravity north -splice 0x38 -font /usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc -fill '#fcf4df' -pointsize 17 -annotate +0+5 "$2" "$B/rows/p$1.png"
}
panel original "旧版成片  ·  1 次采样"
panel raw "8 次采样  ·  关闭光照降噪"
panel 8 "8 次采样  ·  降噪  ·  0.52 秒/帧"
panel 16 "16 次采样  ·  降噪  ·  0.73 秒/帧  ·  采用"
panel 32 "32 次采样  ·  降噪  ·  1.18 秒/帧"
panel 128 "128 次采样  ·  降噪  ·  参考帧"
montage "$B"/rows/p{original,raw,8,16,32,128}.png -tile 2x -background '#161b22' -geometry +2+2 -quality 97 compare.jpg
