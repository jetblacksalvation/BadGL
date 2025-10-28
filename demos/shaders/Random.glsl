#version 330 core
namespace random {
public struct generator
{
    private uint state;

    __init(in const uint seed)
    {
        state = seed;
    }

    [mutating] public uint next_uint()
    {
        state ^= (state << 13);
        state ^= (state >> 17);
        state ^= (state << 5);
        return state;
    }

    [mutating] public float next_float()
    {
        return float(next_uint()) / float(0xFFFFFFFF);
    }

    [mutating] public float2 next_float2()
    {
        return float2(next_float(), next_float());
    }

    [mutating] public float3 next_float3()
    {
            return float3(next_float(), next_float(), next_float());
    }
};
}