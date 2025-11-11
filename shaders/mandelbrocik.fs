#version 410

in vec2 fragTexCoord;

uniform int maxIterations;
uniform float zoom;

out vec4 finalColor;

vec2 ComplexSquare(vec2 vector)
{
    return vec2(vector.x * vector.x - vector.y * vector.y, 2.0 * vector.x * vector.y);
}

// f(z) = z^2 + c
vec2 Function(vec2 z, vec2 c)
{
    return ComplexSquare(z) + c;
}

int GetMandelbrotIterations(vec2 c)
{
    int iterations = 0;
    vec2 z = vec2(0.0);

    for (; iterations < maxIterations; iterations++)
    {
        if (dot(z, z) > 4.0)
        {
            break;
        }

        z = Function(z, c);
    }

    return iterations;
}

void main()
{
        vec2 uv = fragTexCoord * 2.0 - 1.0;

        int iterations = GetMandelbrotIterations(fragTexCoord);
        float color = 1.0 - (float(iterations) / float(maxIterations));
        vec3 grayScale = vec3(color);

        finalColor = vec4(grayScale, 1.0);  // bright = escaped, dark = trapped


}