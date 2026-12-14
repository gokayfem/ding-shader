#pragma once
#include <cmath>
namespace simd {
typedef float float3 __attribute__((ext_vector_type(3)));
typedef float float4 __attribute__((ext_vector_type(4)));
inline float dot(float3 a,float3 b){auto v=a*b;return v.x+v.y+v.z;}
inline float3 cross(float3 a,float3 b){return a.yzx*b.zxy-a.zxy*b.yzx;}
inline float length(float3 a){return __builtin_sqrtf(dot(a,a));}
inline float3 normalize(float3 a){return a/length(a);}
}
