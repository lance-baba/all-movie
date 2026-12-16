set -eu
cd "$B/3"
for samples in 8 16 32 128; do
 mkdir -p "$B/test$samples"
 SPP=$samples ../movie 317 318 319 320 321 2>"$B/test$samples/log"
 cp frames/{317,318,319,320,321}.ppm "$B/test$samples/"
done
RAW=1 SPP=8 ../movie 319 2>"$B/rawlog"
cp frames/319.ppm ../raw.ppm
