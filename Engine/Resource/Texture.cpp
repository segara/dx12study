#include "../Utils/pch.h"
#include "Texture.h"
#include "../Engine/Engine.h"

void Texture::Init(const wstring& path)
{
	CreateTexture(path);
	CreateView();
}

void Texture::CreateTexture(const wstring& path)
{
	wstring ext = fs::path(path).extension();

	if (ext == L".dds")
	{
		LoadFromDDSFile(path.c_str(), DDS_FLAGS_NONE, nullptr, _image);
	}
	else if (ext == L".tga")
	{
		LoadFromTGAFile(path.c_str(), nullptr, _image);
	}
	else
	{
		LoadFromWICFile(path.c_str(), WIC_FLAGS_NONE, nullptr, _image);
	}			
	HRESULT hr = ::CreateTexture(
		DEVICE.Get(),
		_image.GetMetadata(),
		&_tex2D);
	if (FAILED(hr))
	{
		throw std::exception("Failed to create texture");
	}

	vector<D3D12_SUBRESOURCE_DATA> subresources;
	hr = ::PrepareUpload(
		DEVICE.Get(),
		_image.GetImages(),
		_image.GetImageCount(),
		_image.GetMetadata(),
		subresources);

	if (FAILED(hr))
	{
		throw std::exception("Failed to prepare texture upload");
	}

	const UINT64 uploadBufferSize = GetRequiredIntermediateSize(_tex2D.Get(), 0, static_cast<UINT>(subresources.size()));

	D3D12_HEAP_PROPERTIES heapProps = CD3DX12_HEAP_PROPERTIES(D3D12_HEAP_TYPE_UPLOAD);
	D3D12_RESOURCE_DESC resDesc = CD3DX12_RESOURCE_DESC::Buffer(uploadBufferSize);

	ComPtr<ID3D12Resource> uploadBuffer;

	hr = DEVICE->CreateCommittedResource(
		&heapProps,
		D3D12_HEAP_FLAG_NONE,
		&resDesc,
		D3D12_RESOURCE_STATE_GENERIC_READ,
		nullptr,
		IID_PPV_ARGS(&uploadBuffer));

	if (FAILED(hr))
	{
		throw std::exception("Failed to create upload buffer");
	}	

	::UpdateSubresources(
		RESOURCE_CMD_LIST.Get(),
		_tex2D.Get(),
		uploadBuffer.Get(),
		0, 0,
		static_cast<UINT>(subresources.size()),
		subresources.data());

	GEngine->GetCommandQueue()->FlushResourceCommandQueue();
}