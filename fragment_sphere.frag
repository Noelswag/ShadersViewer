#version 430 core

out vec4 FragColor;
//in vec3 fcolor;
uniform vec2 resolution;

vec3 C;
float r;
vec2 UV;
vec3 r0;
vec3 rd;
vec3 OC;

float a;
float b;
float c;
float disc;

vec4 sphereColor;


void initialiseVariables()
{
    C = vec3(0.0, 0.0, -0.5);
    r = 0.25;
    UV = (gl_FragCoord.xy/resolution.xy) * 2 - vec2(1.0);
    UV.x *= resolution.x/resolution.y;
    r0 = (0.0, 0.0, 0.0);
    rd = normalize(vec3(UV, -1) - r0);
    OC = r0 - C;
    sphereColor = vec4(1.0, 0.0, 0.0, 1.0);
}

void raycast()
{
    a = dot(rd, rd);
    b = 2 * dot(OC);
    c = dot(OC, OC);
    disc = pow(b, 2) - 4 * a * c;
}

void paint()
{
    if (disc < 0)
    {
        discard;
    }
    else
    {
        float t1;
        float t2;
        t1 = (-b + sqrt(disc)) /2 * a;
        t2 = (-b - sqrt(disc)) /2 * a;
        //t1 is always greater than t2
        if(t1 < 0)
        {
            discard;
        }
        else
        {
            if(t2 < 0)
            {
                //use t1
            }
            else
            {
                //use t2
            }
            FragColor = sphereColor;
        }


    }
}
void main(void)
{
    initialiseVariables();
    raycast();
    paint();



}



