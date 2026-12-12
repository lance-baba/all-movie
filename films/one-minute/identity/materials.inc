const swatch=await new T.TextureLoader().loadAsync('assets/medium.png')
swatch.colorSpace=T.SRGBColorSpace
const heritage=await new T.TextureLoader().loadAsync('assets/anchor.png')
heritage.colorSpace=T.SRGBColorSpace
// Small, fixed patches of knit from the original wardrobe give both camera scales
// the same stitch character. Dye is independent of the source brightness.
function jersey(material,hat){
 material.onBeforeCompile=h=>{
   h.uniforms.sourceCloth={value:heritage}
   h.fragmentShader='uniform sampler2D sourceCloth;\n'+h.fragmentShader.replace('#include <map_fragment>',`
   #include <map_fragment>
   vec2 u=abs(fract(vMapUv*vec2(${hat?'3.2,1.55':'2.7,1.65'}))*2.-1.);
   vec2 q=${hat?'vec2(301.,12.)+u*vec2(135.,33.)':'vec2(608.,1103.)+u*vec2(74.,74.)'};
   float yarn=texture2D(sourceCloth,vec2(q.x/1254.,1.-q.y/1254.)).r;

   vec2 stitches=vMapUv*vec2(${hat?'52.55,42.':'49.4,48.'});
   vec2 cell=fract(stitches)-.5;
   float tilt=abs(cell.x)-.216+.24*cell.y;
   float groove=exp(-68.*tilt*tilt)*(.77+.23*cos(cell.y*5.9));
   float strandLight=cos(tilt*52.+cell.y*7.);
   float aa=1.-smoothstep(.22,.61,max(fwidth(stitches.x),fwidth(stitches.y)));
   float knitting=mix(.95,.58+groove*(1.15+.43*strandLight),aa);
   diffuseColor.rgb*=knitting*(.54+clamp(yarn*${hat?'6.8':'2.2'},0.,1.7));
   `)
 }
 material.customProgramCacheKey=()=>hat?'hat':'scarf'
 return material
}
// The garment dye follows the skinned vertices. Select regions in the rest pose,
// so a sleeve keeps its colour when the hand crosses the waist.
const grain=texcanvas(512,(c,n)=>{
 let pixels=c.createImageData(n,n)
 for(let j=0;j<n*n;j++){
   const q=Math.floor(rand()*255);pixels.data.set([q,rand()*255,rand()*255,255],j*4)
 }
 c.putImageData(pixels,0,0)
})
grain.wrapS=grain.wrapT=T.RepeatWrapping;grain.colorSpace=T.NoColorSpace
for(const [g,P] of people.entries()){
 const style=lookBook.characters[g]
 pose(P,[]);P.faceRest=rot(P.b.Head);P.eyeRest=rot(P.b.REye)
 P.rig.updateMatrixWorld(true)
 const geo=P.skin.geometry,uv=geo.attributes.uv
 const xyz=new Float32Array(geo.attributes.position.count*3)
 for(let i=0;i<geo.attributes.position.count;i++){
  const a=P.skin.getVertexPosition(i,V()).applyMatrix4(P.skin.matrixWorld)
  a.toArray(xyz,3*i)
 }
 geo.setAttribute('restCm',new T.BufferAttribute(xyz,3))
 for(const m of P.skin.material){
  const skin=m.name==='head',hair=m.name==='opacity'
  m.customProgramCacheKey=()=>m.name+g+'1'
  if(hair){
    m.alphaTest=.49;m.roughness=.78;m.color.set(0x645251)
    // Retain the ponytail and flyaways. Remove the solid eyelash cards over the photographed lid line.
    if(g)m.onBeforeCompile=h=>{
      h.vertexShader='attribute vec3 restCm;varying float faceDepth;\n'+h.vertexShader.replace('#include <begin_vertex>','#include <begin_vertex>\nfaceDepth=restCm.z;')
      h.fragmentShader='varying float faceDepth;\n'+h.fragmentShader.replace('#include <map_fragment>','#include <map_fragment>\nif(faceDepth>2.9)discard;')
    }
    continue
  }
  m.map.anisotropy=8;m.color.set(0xffffff)
  m.onBeforeCompile=shader=>{
   shader.uniforms.shellCloth={value:swatch}
   shader.uniforms.casting={value:castSheet}
   shader.uniforms.shellTint={value:new T.Color(style.shell)}
   shader.uniforms.grit={value:grain}
   shader.uniforms.glossAtlas={value:P.maps[m.name+'_specular']}
   shader.vertexShader='attribute vec3 restCm,faceUV;varying vec3 baseP,castUV;\n'+shader.vertexShader.replace('#include <begin_vertex>','#include <begin_vertex>\nbaseP=restCm;castUV=faceUV;')
   const dye=skin?`
     vec2 p=vec2(vMapUv.x,1.-vMapUv.y)*690.;
     if(p.x<132.&&p.y>464.)diffuseColor.rgb*=vec3(.14,.09,.07);
     float eye=1.-smoothstep(10.1,12.1,length(p-vec2(182.,644.)));
     float eyeWhite=1.-smoothstep(24.,42.,length(p-vec2(182.,644.)));
     diffuseColor.rgb*=mix(vec3(.88,.80,.79),vec3(.4,.36,.36),eyeWhite);
     diffuseColor.rgb=mix(diffuseColor.rgb,vec3(.063,.028,.011)*(.52+diffuseColor.r*3.),eye*.75);

     vec3 face=texture2D(casting,castUV.xy).rgb;
     vec3 coarse=textureLod(casting,castUV.xy,3.4).rgb;
     vec3 pores=texture2D(grit,vMapUv*5.3).rgb;
     float lateral=abs(p.x-345.);
     float hairline=smoothstep(97.,158.,lateral)*(1.-smoothstep(178.,201.,lateral))*(1.-smoothstep(219.,256.,p.y));
     diffuseColor.rgb*=1.-hairline*.76;
     face=max(vec3(.004),face+.32*(face-coarse));
     face*=${g}==0?vec3(.94,1.01,1.08):vec3(.97,1.06,1.13);
     // Clip the reference at the jaw in its own coordinates. A vertex-only mask
     // interpolates onto the grey background through the large cheek triangles.
     float faceMix=castUV.z;
     if(${g}==1){
        vec2 photo=vec2(castUV.x,1.-castUV.y)*vec2(1536.,1024.);
        float depthBelow=clamp((photo.y-623.)/331.,0.,1.);
        float edge=265.*sqrt(max(.001,1.-depthBelow*depthBelow));
        float onSkin=1.-smoothstep(edge-72.,edge-24.,abs(photo.x-1172.));
        faceMix*=mix(1.,onSkin,smoothstep(627.,761.,photo.y));
     }
     diffuseColor.rgb=mix(diffuseColor.rgb,face,faceMix*.99);
     diffuseColor.rgb*=1.+(pores.g-.5)*.14*castUV.z;
     if(eyeWhite>.01)diffuseColor.rgb=mix(diffuseColor.rgb,vec3(.013,.005,.0017),eye*.60);
     `:`
     vec2 p=vec2(vMapUv.x,1.-vMapUv.y);
     bool girl=${g}==1;
     if(!girl&&baseP.y>145.5&&abs(baseP.x)<10.8&&baseP.z>-7.)discard;
     float dx=abs(p.x-.5);
     bool hand=girl?(p.y<.275&&dx>.29):(p.y>.813&&dx>.254);
     bool leg=girl?(dx>.194&&p.y>.509):(dx>.218&&p.y<.441);
     bool bib=girl&&(baseP.y>132.&&abs(baseP.x)<5.8&&diffuseColor.r>.27);
     if(!hand&&!leg&&!bib &&baseP.y>73.){
       vec3 cloth=texture2D(grit,vMapUv*7.37).rgb;
       float val=dot(diffuseColor.rgb,vec3(.24,.58,.18));
       float wrinkles=clamp(pow(val/(girl?.034:.075),.79),.15,2.24);
       vec3 dye=shellTint;
       vec2 sampleUV=abs(fract(p*vec2(3.5,7.))-0.5)*2.;
       vec2 region=girl?vec2(594.,1032.)+sampleUV*vec2(65.,86.):vec2(472.,303.)+sampleUV*vec2(122.,152.);
       vec3 fiber=texture2D(shellCloth,vec2(region.x,1254.-region.y)/1254.).rgb;
       float weave=girl?fiber.x*6.9:fiber.z*21.;
       dye*=clamp(.46+.56*weave,.57,2.4);
       
       if(abs(baseP.x)<3.7&&baseP.z>0.&&baseP.y>127.)dye*=.44;
       float placket=(1.-smoothstep(.17,.33,abs(abs(baseP.x)-3.5)))*smoothstep(0.,10.,baseP.z);
       float stitch=smoothstep(.35,.8,cos(13.5*baseP.y))*placket;
       dye*=1.-.4*placket;
       dye+=vec3(.14,.099,.046)*stitch;
       float weather=smoothstep(.66,.90,texture2D(grit,vMapUv*1.08).x)*smoothstep(.47,.73,cloth.g);
       diffuseColor.rgb=dye*wrinkles*(.65+cloth.r*.7)+vec3(.115,.095,.061)*weather;
     }else if(leg||baseP.y<73.)diffuseColor.rgb*=vec3(.43,.49,.54);
     else diffuseColor.rgb*=vec3(.85,.73,.65);
    `
   shader.fragmentShader='uniform sampler2D grit,glossAtlas,casting,shellCloth;uniform vec3 shellTint;varying vec3 baseP,castUV;\n'+shader.fragmentShader.replace('#include <map_fragment>','#include <map_fragment>\n'+dye).replace('#include <roughnessmap_fragment>',`
     #include <roughnessmap_fragment>
     float gl=texture2D(glossAtlas,vMapUv).r;
     roughnessFactor=${skin?'mix(.71-.19*smoothstep(.035,.33,gl)+castUV.z*.15*(pores.r-.5),.35,eyeWhite)':style.shellRoughness+'-.13*smoothstep(.035,.53,gl)'};`)
   if(skin)shader.fragmentShader=shader.fragmentShader.replace('#include <opaque_fragment>',`
      vec3 R=reflect(-normalize(vViewPosition),normalize(normal));
      outgoingLight+=diffuseColor.rgb*vec3(.078,.048,.046);
      float cheeks=smoothstep(72.,125.,lateral)*(1.-smoothstep(132.,154.,lateral))*smoothstep(111.,177.,p.y)*(1.-smoothstep(324.,346.,p.y));
      float underJaw=smoothstep(338.,393.,p.y)*(1.-smoothstep(425.,479.,p.y));
      outgoingLight*=1.-.29*cheeks-.26*underJaw;
      // Carry the silvering temple back above the ear, where the neutral scalp was shaved.
      if(${g}==0 && p.y<340.){
       float grey=smoothstep(104.,163.,lateral)*(1.-smoothstep(161.,192.+19.*(1.-smoothstep(161.,181.,lateral)),p.y));
       float fibre=texture2D(grit,vec2(.027*(p.x-.24*p.y),.002*p.y)).r;
       outgoingLight=mix(outgoingLight,vec3(.019,.013,.009)*(.29+fibre*1.8),grey*.94);
      }
      // Diffuse fill on the turning jaw; avoid black creases in grazing light.
      if(p.y>277.&&p.y<432.)outgoingLight+=diffuseColor.rgb*.082*smoothstep(288.,354.,p.y);
      if(p.y>458.&&p.x<134.)outgoingLight*=.33;
      vec3 direction=normalize((viewMatrix*vec4(-.28,.36,.81,0.)).xyz);
      float catchLight=1.-smoothstep(.32,2.04,length(p-vec2(178.,641.)));
      catchLight+=.45*(1.-smoothstep(.21,1.74,length(p-vec2(184.,642.))));
      outgoingLight=mix(outgoingLight,.64*diffuseColor.rgb+vec3(.25,.20,.17)*smoothstep(.958,1.,dot(R,direction))+.59*catchLight,eyeWhite);
      #include <opaque_fragment>
   `)
  }
 }
}
