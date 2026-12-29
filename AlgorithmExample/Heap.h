#pragma once
#include<vector>

/// <summary>
/// 배열 기반 최대 힙. 부모는 항상 자식보다 크거나 같다
/// </summary>
class Heap
{
public:
	/// <summary>
	/// 빈 힙을 생성한다
	/// </summary>
	Heap() = default;

	/// <summary>
	/// 정렬되지 않은 배열을 O(n)에 힙으로 만든다
	/// </summary>
	/// <param name="values">힙으로 만들 값들</param>
	explicit Heap(const std::vector<int>& values);

	/// <summary>
	/// 값을 삽입한다. 중복 값도 허용
	/// </summary>
	/// <param name="value">삽입할 값</param>
	void Insert(int value);

	/// <summary>
	/// 최댓값(루트)을 제거하고 반환한다. 비어 있으면 예외를 던진다
	/// </summary>
	/// <returns></returns>
	int Pop();

	/// <summary>
	/// 최댓값(루트)을 제거하지 않고 반환한다. 비어 있으면 예외를 던진다
	/// </summary>
	/// <returns></returns>
	int Top() const;

	/// <summary>
	/// 힙이 비어 있으면 true를 반환한다
	/// </summary>
	/// <returns></returns>
	bool IsEmpty() const;

	/// <summary>
	/// 배열에 저장된 순서(레벨 순서)대로 출력한다
	/// </summary>
	void Print() const;

private:
	/// <summary>
	/// 완전 이진 트리를 레벨 순서로 저장한 배열. 0번이 루트
	/// </summary>
	std::vector<int> m_data;

	/// <summary>
	/// 부모보다 큰 동안 부모와 교환하며 위로 올린다
	/// </summary>
	/// <param name="index">올릴 노드의 인덱스</param>
	void HeapifyUp(int index);

	/// <summary>
	/// 자식보다 작은 동안 더 큰 자식과 교환하며 아래로 내린다
	/// </summary>
	/// <param name="index">내릴 노드의 인덱스</param>
	void HeapifyDown(int index);
};

