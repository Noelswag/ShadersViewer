#version 430 core

out vec4 FragColor;
in vec3 fcolor;
uniform vec2 resolution;

uniform float halfW;
uniform float halfH;

uniform int mode;
float x;
float y;
float left;
float down;

float smallest()
{
    if (resolution.x < resolution.y)
        return resolution.x/10;
    else
        return resolution.y/10;
}

void splice()
{
    float sizeofbar = resolution.y/50;
    float currentbar = y/sizeofbar;
    if(int(currentbar) % 2 == 1)
    {
        discard;
    }
}

void calculateCircle()
{
    vec2 centre = vec2(left,down);
    if(distance(centre,gl_FragCoord.xy) < smallest())
    {
        discard;
    }
}


void mode1()
{
    if(x < left)
    {
        FragColor = vec4(1.0, 0.0, 0.0, 1.0);
    }
    else
    {
        FragColor = vec4(1.0, 1.0, 1.0, 1.0);
    }
}

void mode2()
{
    if(x < left && y >= down)
    {
        FragColor = vec4(1.0, 0.0, 0.0, 1.0);
    }
    if(x>=left && y >=down)
    {
        FragColor = vec4(0.0, 0.0, 1.0, 1.0);
    }
    if(x < left && y < down)
    {
        FragColor = vec4(1.0, 1.0, 0.0, 1.0);
    }
    if(x >= left && y < down)
    {
        FragColor = vec4(0.0, 1.0, 0.0, 1.0);

    }
}

void mode3()
{
    mode2();
    splice();
}

void mode4()
{
    FragColor = vec4(fcolor ,1.0);
    calculateCircle();

}
void main(void)
{
    left = halfW;
    down = halfH;
    x = gl_FragCoord.x;
    y = gl_FragCoord.y;


    switch(mode)
    {
        case 1:
        mode1();
        break;

        case 2:
        mode2();
        break;

        case 3:
        mode3();
        break;

        case 4:
        mode4();
        break;
    }





}



