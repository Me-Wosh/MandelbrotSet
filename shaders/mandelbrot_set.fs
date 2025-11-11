#version 410

in vec2 fragTexCoord;

uniform int maxIterations;
uniform vec2 limits;
uniform vec2 offset;
uniform float zoom;

out vec4 finalColor;

struct Complex
{
    float real;
    float imag;
};

Complex ComplexSquare(Complex complex)
{
    return Complex(complex.real * complex.real - complex.imag * complex.imag, complex.real * complex.imag + complex.real * complex.imag);
}

Complex ComplexAdd(Complex complex1, Complex complex2)
{
    return Complex(complex1.real + complex2.real, complex1.imag + complex2.imag);
}

// f(z) = z^2 + c
Complex Function(Complex z, Complex c)
{
    return ComplexAdd(ComplexSquare(z), c);
}

int GetMandelbrotIterations(Complex c)
{
    int iterations = 0;
    Complex z = Complex(0, 0);

    for (; iterations < maxIterations; iterations++)
    {
        if (abs(z.real) > 2.0 || abs(z.imag) > 2.0)
        {
            break;
        }

        z = Function(z, c);
    }

    return iterations;
}

void main()
{
    float x = (fragTexCoord.x * limits.x - limits.x / 2.0) / zoom;
    float y = (fragTexCoord.y * limits.y - limits.y / 2.0) / zoom;

    x += offset.x;
    y -= offset.y;

    Complex c = Complex(x, y);

    int iterations = GetMandelbrotIterations(c);
    float colorIntensity = 1 - (float(iterations) / float(maxIterations));
    vec3 grayScale = vec3(colorIntensity);

    finalColor = vec4(grayScale, 1);
}