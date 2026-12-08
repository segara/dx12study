#pragma once

// 각종 include
#include <windows.h>
#include <tchar.h>
#include <memory>
#include <string>
#include <vector>
#include <array>
#include <list>
#include <map>

#include "d3dx12.h"
#include <d3d12.h>
#include <wrl.h>
#include <d3dcompiler.h>
#include <dxgi.h>
#include <DirectXMath.h>
#include <DirectXPackedVector.h>
#include <DirectXColors.h>
using namespace DirectX;
using namespace DirectX::PackedVector;
using namespace Microsoft::WRL;

#include <DirectXTex.h>
#include <DirectXTex.inl>

// 각종 lib
#pragma comment(lib, "d3d12")
#pragma comment(lib, "dxgi")
#pragma comment(lib, "dxguid")
#pragma comment(lib, "d3dcompiler")

#pragma comment(lib, "DirectXTex.lib")

// 각종 typedef
using int8		= __int8;
using int16		= __int16;
using int32		= __int32;
using int64		= __int64;
using uint8		= unsigned __int8;
using uint16	= unsigned __int16;
using uint32	= unsigned __int32;
using uint64	= unsigned __int64;
using Vec2		= XMFLOAT2;
using Vec3		= XMFLOAT3;
using Vec4		= XMFLOAT4;
using Matrix	= XMMATRIX;

enum class CBV_REGISTER : uint8
{
	b0,
	b1,
	b2,
	b3,
	b4,
	END
};	

enum class SRV_REGISTER : uint8
{
	t0 = static_cast<uint8>(CBV_REGISTER::END),
	t2,
	t3,
	t4,
	END
};

enum
{
	SWAP_CHAIN_BUFFER_COUNT = 2,
	CBV_REGISTER_COUNT = static_cast<uint32>(CBV_REGISTER::END),
	SRV_REGISTER_COUNT = static_cast<uint32>(SRV_REGISTER::END) - static_cast<uint32>(CBV_REGISTER::END),
	REGISTER_COUNT = static_cast<uint32>(SRV_REGISTER::END)
};

struct WindowInfo
{
	HWND hwnd;
	int32 width;
	int32 height;
	bool windowed; //창모드, 전체화면
};

struct Vertex
{
	Vec3 pos;
	Vec4 color;
	Vec2 uv;
};

struct Transform
{
	Vec4 offset;
};
#define DEVICE GEngine->GetDevice()->GetDevice()
#define CMD_LIST GEngine->GetCommandQueue()->GetCmdList()
#define RESOURCE_CMD_LIST GEngine->GetCommandQueue()->GetResourceCmdList()
#define ROOT_SIGNATURE	GEngine->GetRootSignature()->GetSignature()

class Engine; //전방선언;
//extern은 **"이 변수나 함수의 실제 정의는 다른 곳에 있다"**고 컴파일러에게 알려주는 키워드입니다.
extern std::unique_ptr<Engine> GEngine;

using namespace std;

#include <filesystem>
namespace fs = std::filesystem;