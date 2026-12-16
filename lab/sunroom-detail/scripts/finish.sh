set -eu
test -s views/new19.jpg
python pack.py
mkdir -p thumb
for jpg in views/new*.jpg views/sunroom.jpg; do
  convert "$jpg" -thumbnail 420x210 -quality 81 "thumb/${jpg##*/}"
done
sha256sum -c SHA256SUMS
python ../../skills/cinematic/gate.py . stills
