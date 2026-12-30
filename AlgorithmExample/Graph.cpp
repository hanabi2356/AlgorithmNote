#include "Graph.h"
#include<algorithm>
#include<iostream>
#include<limits>

namespace
{
	/// <summary>
	/// 간선 없음을 나타내는 값. 가중치 0인 간선과 구분하기 위해 0을 쓰지 않는다
	/// </summary>
	constexpr int NO_EDGE = std::numeric_limits<int>::max();
}

/// <summary>
/// 정점 개수만큼 빈 간선 목록을 만든다
/// </summary>
/// <param name="vertexCount">정점 개수</param>
/// <param name="isDirected">방향 그래프 여부</param>
ListGraph::ListGraph(int vertexCount, bool isDirected)
	:m_adj(vertexCount), m_isDirected(isDirected)
{
}

/// <summary>
/// from의 목록에 to를 넣고, 무방향이면 반대쪽에도 넣는다
/// </summary>
/// <param name="from">출발 정점</param>
/// <param name="to">도착 정점</param>
/// <param name="weight">가중치</param>
void ListGraph::AddEdge(int from, int to, int weight)
{
	std::vector<Edge>& fromEdges = m_adj.at(from);
	std::vector<Edge>& toEdges = m_adj.at(to);

	fromEdges.push_back({ to, weight });

	//from == to(자기 자신으로 가는 간선)이면 두 번 저장하지 않는다
	if (m_isDirected == false && from != to) toEdges.push_back({ from, weight });
}

/// <summary>
/// from의 목록에서 to를 지우고, 무방향이면 반대쪽도 지운다
/// </summary>
/// <param name="from">출발 정점</param>
/// <param name="to">도착 정점</param>
void ListGraph::RemoveEdge(int from, int to)
{
	EraseOneWay(from, to);
	if (m_isDirected == false) EraseOneWay(to, from);

}

/// <summary>
/// from의 간선 목록을 차례로 확인하며 to를 찾는다
/// </summary>
/// <param name="from">출발 정점</param>
/// <param name="to">도착 정점</param>
/// <returns></returns>
bool ListGraph::HasEdge(int from, int to) const
{
	for (const Edge& edge : m_adj.at(from))
	{
		if (edge.to == to) return true;
	}
	return false;
}

/// <summary>
/// 정점마다 간선 목록을 순회하며 "정점: 이웃(가중치)" 형태로 출력한다
/// </summary>
void ListGraph::Print() const
{
	for (std::size_t v = 0; v < m_adj.size(); v++)
	{
		std::cout << ": ";
		for (const Edge& edge : m_adj[v])
		{
			std::cout << edge.to << "(" << edge.weight << ") ";
		}
		std::cout << '\n';
	}
}

/// <summary>
/// remove_if로 남길 간선을 앞으로 모은 뒤, 뒤에 남은 부분을 erase로 제거한다
/// </summary>
/// <param name="from">출발 정점</param>
/// <param name="to">도착 정점</param>
void ListGraph::EraseOneWay(int from, int to)
{
	std::vector<Edge>& edges = m_adj.at(from);
	edges.erase(std::remove_if(edges.begin(), edges.end(), 
		[to](const Edge& edge) {return edge.to == to; }), 
		edges.end());
}

/// <summary>
/// V x V 행렬을 만들고 모든 칸을 NO_EDGE로 채운다
/// </summary>
/// <param name="vertexCount">정점 개수</param>
/// <param name="isDirected">방향 그래프 여부</param>
MatrixGraph::MatrixGraph(int vertexCount, bool isDirected)
	:m_matrix(vertexCount, std::vector<int>(vertexCount, NO_EDGE)), m_isDirected(isDirected)
{
}

/// <summary>
/// [from][to]에 가중치를 쓰고, 무방향이면 대칭 위치 [to][from]에도 쓴다
/// </summary>
/// <param name="from">출발 정점</param>
/// <param name="to">도착 정점</param>
/// <param name="weight">가중치</param>
void MatrixGraph::AddEdge(int from, int to, int weight)
{
	m_matrix.at(from).at(to) = weight;
	if (m_isDirected == false) m_matrix.at(to).at(from) = weight;
}

/// <summary>
/// 해당 칸을 NO_EDGE로 되돌린다
/// </summary>
/// <param name="from">출발 정점</param>
/// <param name="to">도착 정점</param>
void MatrixGraph::RemoveEdge(int from, int to)
{
	AddEdge(from, to, NO_EDGE);
}

/// <summary>
/// 해당 칸 하나만 확인하므로 O(1)이다
/// </summary>
/// <param name="from">출발 정점</param>
/// <param name="to">도착 정점</param>
/// <returns></returns>
bool MatrixGraph::HasEdge(int from, int to) const
{
	return m_matrix.at(from).at(to) != NO_EDGE;
}

/// <summary>
/// 행이 출발 정점, 열이 도착 정점인 표로 출력한다
/// </summary>
void MatrixGraph::Print() const
{
	for (const std::vector<int>& row : m_matrix)
	{
		for (int weight : row)
		{
			if (weight == NO_EDGE) std::cout << ". ";
			else std::cout << weight << ' ';
		}
		std::cout << '\n';
	}
}

/// <summary>
/// 같은 무방향 그래프를 두 방식으로 만들어 출력과 간선 삭제를 비교한다
/// </summary>
/// <returns></returns>
int main()
{
	ListGraph list(5);
	list.AddEdge(0, 1, 4);
	list.AddEdge(0, 2, 1);
	list.AddEdge(1, 2, 2);
	list.AddEdge(1, 3, 5);
	list.AddEdge(3, 4, 3);

	list.Print();
	// 0: 1(4) 2(1)
	// 1: 0(4) 2(2) 3(5)
	// 2: 0(1) 1(2)
	// 3: 1(5) 4(3)
	// 4: 3(3)

	list.RemoveEdge(1, 2);
	std::cout << list.HasEdge(2, 1) << "\n\n";   // 0 (반대쪽도 삭제됨)

	MatrixGraph matrix(5);
	matrix.AddEdge(0, 1, 4);
	matrix.AddEdge(0, 2, 1);
	matrix.AddEdge(1, 2, 2);
	matrix.AddEdge(1, 3, 5);
	matrix.AddEdge(3, 4, 3);

	matrix.Print();
	// . 4 1 . .
	// 4 . 2 5 .
	// 1 2 . . .
	// . 5 . . 3
	// . . . 3 .
	// 무방향이므로 대각선을 기준으로 대칭이다

	matrix.RemoveEdge(1, 2);
	std::cout << matrix.HasEdge(2, 1) << '\n';   // 0

	return 0;
}