#pragma once

#include "vec2.hpp"

namespace Tc
{
    //3x3 matrix (last three cells are unused)
    struct Mat3
    {
        float Cells[9] = { 0 };

        Vec2 TransformVector(Vec2 v);

        //elements in glsl matrices are stored contiguosly in columns (as opposed to rows)
        Mat3 AsColumnMajor();

        bool operator==(const Mat3&) const = default;
    };

    #define MAT3_IDENTITY Tc::Mat3 { 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f }
}
