

layout (location = 0) in vec3 aPos;
varying highp vec3 color;
void main()
{
	gl_Position = vec4(aPos.x*{}, aPos.y, aPos.z, 1.0);
	color = vec3(1,1,1);
}
   