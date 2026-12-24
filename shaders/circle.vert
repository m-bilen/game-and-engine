#version 460 core
		layout(location = 0) in vec2 aPos;	
		uniform vec2 uKonum;
		uniform float uOran;
		out vec2 vYerel;
		
		void main()
{	
	vYerel = aPos;
	vec2 p = aPos + uKonum;
	gl_Position = vec4(p.x / uOran, p.y, 0.0, 1.0);
}