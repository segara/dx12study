cbuffer TEST_B0 : register(b0)
{
    float4 offset0;
};
cbuffer TEST_B1 : register(b1)
{
    float4 offset1;
};

Texture2D tex : register(t0);
SamplerState samplerState : register(s0);

struct VS_IN
{
    float3 pos : POSITION;
    float4 color : COLOR;
    float2 uv : TEXCOORD;
};

struct VS_OUT
{
    float4 pos : SV_Position;
    float4 color : COLOR;
    float2 uv : TEXCOORD;
};

VS_OUT VS_Main(VS_IN input)
{
    VS_OUT output = (VS_OUT) 0;
    output.pos = float4(input.pos, 1.f);
    output.pos.xy += offset0.xy;
    output.color = input.color;
    output.color.rgb += offset1.rgb; 
    output.uv = input.uv;
    
    return output;
}

float4 PS_Main(VS_OUT input) : SV_Target
{
    float4 color = tex.Sample(samplerState, input.uv);
    return color;
}