in vec2 grid;
out vec2 uv;
void main(){
 uv=grid;
 gl_Position=vec4(grid*2.-1.,0.,1.);
}
