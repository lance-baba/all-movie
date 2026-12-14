// Preserve the original quay finish without inheriting boat seams or corrosion.
// This matches the approved distant appearance, not a close-up textile model.
inline void rainwear(V p,V &c,V &n){
    float g=noise(p*245),h=noise(p*51),j=noise(p*157);
    float a=fbm(p*V(6,.43,6),4),b=fbm(p*2,4);
    float scuff=remap(.614,.705,.30*b+.21*h+.39*a+.10*g+.09*remap(.34,-.2,p.y));
    float pits=remap(.706,.813,.62*j+.38*g);
    c=mix(c,rgb(0x803412),sat(scuff+.31*pits))*(.64+.51*g+.21*b)*(.97-.48*remap(.51,.78,a));
    n=(n+V(g-.5,h-.5,j-.5)*(.045+.29*scuff+.11*pits)).unit();
}
