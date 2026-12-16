// Linear-light defocus for a two-plane portrait shot.
// Filter distant radiance only. Keep the subpixel coverage of fine hair.
void distantFocus(int W,int H,vector<V>&pix,vector<V>&farColor,vector<float>&coverage){
 int r=max(2,W/132);
#ifdef SERENE
 r=max(1,int(r*(1-.79*ease(22.7,25.1,T))+.5));
#endif
 vector<V> row(W*H);
 vector<float> weight(W*H);
 #pragma omp parallel for
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
 int a=j*W+i;
 if(coverage[a]==0)continue;
 V sum;float count=0;
 for(int k=-r;k<=r;k++){
 int b=j*W+clamp(i+k,0,W-1);
 float w=1.f-abs(k)/float(r+1);
 sum=sum+farColor[b]*w;count+=coverage[b]*w;}
 row[a]=sum;weight[a]=count;}
 #pragma omp parallel for
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
 int a=j*W+i;
 if(coverage[a]==0)continue;
 V sum;float count=0;
 for(int k=-r;k<=r;k++){
 int b=clamp(j+k,0,H-1)*W+i;
 float w=1.f-abs(k)/float(r+1);
 sum=sum+row[b]*w;count+=weight[b]*w;}
 pix[a]=pix[a]-farColor[a]+sum*(coverage[a]/count);}
}
