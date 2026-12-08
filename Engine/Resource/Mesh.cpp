#include "../Utils/pch.h"
#include "Mesh.h"
#include "../Engine/Engine.h"


void Mesh::Init(const std::vector<Vertex>& vec, const std::vector<uint32>& indices)
{
	CreateVertexBuffer(const_cast<std::vector<Vertex>&>(vec));
	CreateIndexBuffer(const_cast<std::vector<uint32>&>(indices));

	

}

void Mesh::Render()
{
	CMD_LIST->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
	CMD_LIST->IASetVertexBuffers(0, 1, &_vetexBufferView);
	CMD_LIST->IASetIndexBuffer(&_indexBufferView);

	//ram -> gpu ram -> gpu resgister (에 gpu ram 주소값만 셋팅)
	//GEngine->GetConstantBuffer()->PushData(0, &_transform, sizeof(Transform));
	//GEngine->GetConstantBuffer()->PushData(1, &_transform, sizeof(Transform));
	
	{
		// [1단계] 상수 버퍼에 데이터 기록 + CBV 핸들 획득
		//  - _transform 을 상수 버퍼(업로드 힙, Map 된 상태)의 다음 칸(_currentIndex)에 memcpy 한다.
		//    -> 이 줄이 끝나는 순간 데이터는 이미 GPU 가 읽을 수 있는 메모리 안에 있다.
		//  - 그 칸을 가리키는 CBV 디스크립터의 CPU 핸들(CPU 전용 힙 안의 위치)을 돌려받는다.
		//  - 이 시점에는 셰이더에 바인딩되지 않는다. (핸들만 얻는 단계)
		D3D12_CPU_DESCRIPTOR_HANDLE handle = GEngine->GetConstantBuffer()->PushDataAndGetCBV(&_transform, sizeof(Transform));

		// [2단계] 셰이더용 디스크립터 힙으로 CBV 복사
		//  - 1단계에서 얻은 핸들(원본)의 디스크립터를 TableDescriptorHeap(셰이더에서 보이는 힙)의
		//    현재 그룹 중 b0 레지스터 위치로 복사한다. (CopyDescriptors, 호출 즉시 CPU 에서 수행)
		//  - 실제로 GPU 에 바인딩되는 것은 이후 CommitTable() 에서 일어난다.
		GEngine->GetTableDescriptorHeap()->SetCBV(handle, CBV_REGISTER::b0);

		GEngine->GetTableDescriptorHeap()->SetSRV(_texture->GetCpuDescriptorHandle(), SRV_REGISTER::t0);
	}
	
	GEngine->GetTableDescriptorHeap()->CommitTable();	
	//CMD_LIST->
	//CMD_LIST->DrawInstanced(_vertexCount,1,0,0);
	CMD_LIST->DrawIndexedInstanced(_indexCount, 1, 0, 0, 0);

}

void Mesh::CreateVertexBuffer(std::vector<Vertex>& vec)
{
	_vertexCount = static_cast<uint32>(vec.size());
	uint32 bufferSize = _vertexCount * sizeof(Vertex);

	D3D12_HEAP_PROPERTIES heapProperty = CD3DX12_HEAP_PROPERTIES(D3D12_HEAP_TYPE_UPLOAD); //D3D12_HEAP_TYPE_UPLOAD
	D3D12_RESOURCE_DESC desc = CD3DX12_RESOURCE_DESC::Buffer(bufferSize);

	//gpu 버퍼 할당
	DEVICE->CreateCommittedResource(
		&heapProperty,
		D3D12_HEAP_FLAG_NONE,
		&desc,
		D3D12_RESOURCE_STATE_GENERIC_READ,
		nullptr,
		IID_PPV_ARGS(&_vertexBuffer)
	);

	void* vertexDataBuffer = nullptr;
	CD3DX12_RANGE readRange(0, 0);
	_vertexBuffer->Map(0, &readRange, &vertexDataBuffer); //gpu 쓰기시작
	::memcpy(vertexDataBuffer, &vec[0], bufferSize);
	_vertexBuffer->Unmap(0, nullptr);

	_vetexBufferView.BufferLocation = _vertexBuffer->GetGPUVirtualAddress();
	_vetexBufferView.StrideInBytes = sizeof(Vertex);
	_vetexBufferView.SizeInBytes = bufferSize;
}

void Mesh::CreateIndexBuffer(std::vector<uint32>& buffer)
{
	_indexCount = static_cast<uint32>(buffer.size());
	uint32 bufferSize = _indexCount * sizeof(uint32);

	D3D12_HEAP_PROPERTIES heapProperty = CD3DX12_HEAP_PROPERTIES(D3D12_HEAP_TYPE_UPLOAD); //D3D12_HEAP_TYPE_UPLOAD
	D3D12_RESOURCE_DESC desc = CD3DX12_RESOURCE_DESC::Buffer(bufferSize);

	//gpu 버퍼 할당
	DEVICE->CreateCommittedResource(
		&heapProperty,
		D3D12_HEAP_FLAG_NONE,
		&desc,
		D3D12_RESOURCE_STATE_GENERIC_READ,
		nullptr,
		IID_PPV_ARGS(&_indexBuffer)
	);

	void* indexDataBuffer = nullptr;
	CD3DX12_RANGE readRange(0, 0);
	_indexBuffer->Map(0, &readRange, &indexDataBuffer); //gpu 쓰기시작
	::memcpy(indexDataBuffer, &buffer[0], bufferSize);
	_indexBuffer->Unmap(0, nullptr);

	_indexBufferView.BufferLocation = _indexBuffer->GetGPUVirtualAddress();
	_indexBufferView.Format = DXGI_FORMAT_R32_UINT;
	_indexBufferView.SizeInBytes = bufferSize;
}
