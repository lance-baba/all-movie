set -eu
select="eq(n,0)"
for f in 195 408 742 1026 1226 1492 1556 1741 1842 2121 2307 2457 2521 2787 3198 3504 3760 4224 4392 4499 4628 4817 5021 5111 5232 5398 5664 5776 5973 6342 6476; do
  select="$select+eq(n,$f)"
done
ffmpeg -v error -y -threads 4 -i film.mp4 -vf "select='$select',scale=320:180,tile=4x8:padding=2:margin=2:color=0x161616" -frames:v 1 -q:v 2 review/cuts.jpg
