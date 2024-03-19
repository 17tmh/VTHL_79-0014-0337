#include "float_helper.h"

static float myabs(float f)
{
    if (f >= 0.)
        return f;
    else
        return f * (-1.);
}

static float max(float f1, float f2)
{
    if (f1 > f2)
        return f1;
    else
        return f2;
}

bool FloatsAreClose(float f1, float f2, float epsilon)
{
    float difference = myabs(f1 - f2);
    if (difference <= epsilon)
    {
        return true;
    }
    else
    {
        float epsilonNew = epsilon * max(myabs(f1), myabs(f2));
        return difference <= epsilonNew;
    }
}
