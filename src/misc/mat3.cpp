#include "tc/misc/mat3.hpp"

Tc::Vec2 Tc::Mat3::TransformVector(Vec2 v)
{
    return Vec2(v.Dotp(Vec2(Cells[0], Cells[1])) + Cells[2], v.Dotp(Vec2(Cells[3], Cells[4])) + Cells[5]);
}

Tc::Mat3 Tc::Mat3::AsColumnMajor()
{
    return Mat3{ Cells[0], Cells[3], Cells[6], Cells[1], Cells[4], Cells[7], Cells[2], Cells[5], Cells[8] };
}
