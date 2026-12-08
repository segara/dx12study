#include "pch.h"
#include "Game.h"
#include "Engine/Engine.h"

void Game::Init(const WindowInfo& info)
{
	GEngine->Init(info);
	vector<Vertex> vec(4);
	vec[0].pos = Vec3(-0.5f, 0.5f, 0.5f);
	vec[0].color = Vec4(1.f,0.f, 0.f, 1.f);
	vec[0].uv = Vec2(0.f, 0.f);
	vec[1].pos = Vec3(0.5f, 0.5f, 0.5f);
	vec[1].color = Vec4(0.f,1.f, 0.f, 1.f);
	vec[1].uv = Vec2(1.f, 0.f);
	vec[2].pos = Vec3(0.5f, -0.5f, 0.5f);
	vec[2].color = Vec4(0.f,0.f, 1.f, 1.f);
	vec[2].uv = Vec2(1.f, 1.f);
	vec[3].pos = Vec3(-0.5f, -0.5f, 0.5f);
	vec[3].color = Vec4(0.f, 0.f, 1.f, 1.f);
	vec[3].uv = Vec2(0.f, 1.f);

	vector<uint32> indices = { 0,1,2, 0,2,3 };

	mesh->Init(vec, indices);
	shader->Init(L"../Resources/Shader/default.hlsli");
	texture->Init(L"../Resources/Texture/default.png");
	GEngine->GetCommandQueue()->WaitSync();	
}

void Game::Update()
{
	GEngine->RenderBegin();

	shader->Update();	 //매프레임 pipeline state를 셋팅

	{
		Transform transform;
		transform.offset = Vec4(0.f, 0.f, 0.f, 0.f);
		mesh->SetTransform(transform);
		mesh->SetTexture(texture);
		mesh->Render();
	}

	

	GEngine->RenderEnd();
}
