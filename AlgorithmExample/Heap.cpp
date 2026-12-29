#include "Heap.h"
#include<iostream>
#include<stdexcept>
#include<utility>

/// <summary>
/// 배열을 복사한 뒤, 자식이 있는 마지막 노드부터 루트까지 차례로 내린다
/// </summary>
/// <param name="values">힙으로 만들 값들</param>
Heap::Heap(const std::vector<int>& values)
    :m_data(values)
{
    for (int i = static_cast<int>(m_data.size()) / 2 - 1; i >= 0; i--)
    {
        HeapifyDown(i);
    }
}

/// <summary>
/// 맨 끝에 추가해 완전 이진 트리 모양을 유지한 뒤, 제자리까지 올린다
/// </summary>
/// <param name="value">삽입할 값</param>
void Heap::Insert(int value)
{
    m_data.push_back(value);
    HeapifyUp(static_cast<int>(m_data.size()) - 1);
}

/// <summary>
/// 마지막 값을 루트로 옮기고 끝을 제거한 뒤, 루트를 제자리까지 내린다
/// </summary>
/// <returns></returns>
int Heap::Pop()
{
    const int top = Top();
    m_data[0] = m_data.back();
    m_data.pop_back();
    HeapifyDown(0);
    return top;
}

int Heap::Top() const
{
    if (IsEmpty()) throw std::out_of_range("Heap is Empty");
    return m_data[0];
}

bool Heap::IsEmpty() const
{
    return m_data.empty();
}

void Heap::Print() const
{
    for (int value : m_data)
    {
        std::cout << value << ' ';
    }
    std::cout << '\n';
}

/// <summary>
/// 루트에 도착하거나 부모가 더 크거나 같으면 멈춘다
/// </summary>
/// <param name="index">올릴 노드의 인덱스</param>
void Heap::HeapifyUp(int index)
{
    while (index > 0)
    {
        const int parent = (index - 1) / 2;
        //최대 힙: <= / 최소 힙: >=
        if (m_data[index] <= m_data[parent]) return;

        std::swap(m_data[index], m_data[parent]);
        index = parent;
    }
}

/// <summary>
/// 현재 노드와 두 자식 중 가장 큰 값을 찾고, 그것이 현재 노드이면 멈춘다
/// </summary>
/// <param name="index">내릴 노드의 인덱스</param>
void Heap::HeapifyDown(int index)
{
    const int size = static_cast<int>(m_data.size());

    while (true)
    {
        const int left = index * 2 + 1;
        const int right = index * 2 + 2;
        int largest = index;

        //최대 힙: > / 최소 힙: <
        if (left < size && m_data[left] > m_data[largest]) largest = left;
        if (right < size && m_data[right] > m_data[largest]) largest = right;
        if (index == largest) return;

        std::swap(m_data[index], m_data[largest]);
        index = largest;
    }
}

int main()
{
    Heap heap;
    for (int value : { 50, 30, 70, 20, 40, 60, 80 })
    {
        heap.Insert(value);
    }

    heap.Print();                      // 80 40 70 20 30 50 60
    std::cout << heap.Top() << '\n';   // 80

    heap.Pop();                        // 80 제거 -> 마지막 값 60이 루트로 간 뒤 내려감
    heap.Print();                      // 70 40 60 20 30 50

    Heap built({ 50, 30, 70, 20, 40, 60, 80 });
    while (!built.IsEmpty())
        std::cout << built.Pop() << ' '; // 80 70 60 50 40 30 20
    std::cout << '\n';

    return 0;
}