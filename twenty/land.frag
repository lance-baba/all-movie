in vec3 ground;
in vec3 norm;
in float haze;
out vec4 color;
void main(){
 vec3 n=normalize(norm);
 float light=max(0.,dot(n,normalize(vec3(-.83,-.49,.49))));
 float snow=smoothstep(4480.,5260.,ground.z-1350.*(1.-n.z));
 vec3 rock=mix(vec3(.043,.073,.092),vec3(.34,.38,.38),light);
 vec3 ice=mix(vec3(.18,.25,.32),vec3(1.,.936,.82),light);
 vec3 c=mix(rock,ice,snow);
 float iso=abs(fract((ground.z+30.)/250.)-.5);
 c+=vec3(.097,.073,.045)*(1.-smoothstep(.01,.046+fwidth(ground.z)*.001,iso));
 color=vec4(mix(c,vec3(.46,.54,.64),.41*haze*haze),1.);
}
