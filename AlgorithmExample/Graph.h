#pragma once
#include <vector>

/// <summary>
/// 인접 리스트에 저장하는 간선. 출발 정점은 리스트의 인덱스가 나타낸다
/// </summary>
struct Edge
{
	int to; //도착 정점
	int weight; //가중치
};
/// <summary>
/// 인접 리스트 그래프. 정점마다 연결된 간선만 저장한다
/// </summary>
class ListGraph
{
public:
	/// <summary>
	/// 간선이 없는 그래프를 생성한다
	/// </summary>
	/// <param name="vertexCount">정점 개수. 정점 번호는 0 ~ vertexCount - 1</param>
	/// <param name="isDirected">true면 방향, false면 무방향 그래프</param>
	explicit ListGraph(int vertexCount, bool isDirected = false);

	/// <summary>
	/// 간선을 추가한다. 중복 검사는 하지 않는다
	/// </summary>
	/// <param name="from">출발 정점</param>
	/// <param name="to">도착 정점</param>
	/// <param name="weight">가중치</param>
	void AddEdge(int from, int to, int weight = 1);

	/// <summary>
	/// 간선을 제거한다. 없으면 아무 일도 하지 않는다
	/// </summary>
	/// <param name="from">출발 정점</param>
	/// <param name="to">도착 정점</param>
	void RemoveEdge(int from, int to);

	/// <summary>
	/// 간선이 있으면 true를 반환한다
	/// </summary>
	/// <param name="from">출발 정점</param>
	/// <param name="to">도착 정점</param>
	/// <returns></returns>
	bool HasEdge(int from, int to) const;

	/// <summary>
	/// 정점별로 이웃(가중치)을 출력한다
	/// </summary>
	void Print() const;

private:
	/// <summary>
	/// m_adj[v]는 정점 v에서 나가는 간선 목록
	/// </summary>
	std::vector<std::vector<Edge>>m_adj;

	/// <summary>
	/// true면 방향 그래프
	/// </summary>
	bool m_isDirected;

	/// <summary>
	/// from의 목록에서 to로 가는 간선을 제거한다
	/// </summary>
	/// <param name="from">출발 정점</param>
	/// <param name="to">도착 정점</param>
	void EraseOneWay(int from, int to);
};

/// <summary>
/// 인접 행렬 그래프. 모든 정점 쌍의 가중치를 2차원 배열에 저장한다
/// </summary>
class MatrixGraph
{
public:
	/// <summary>
	/// 간선이 없는 그래프를 생성한다
	/// </summary>
	/// <param name="vertexCount">정점 개수. 정점 번호는 0 ~ vertexCount - 1</param>
	/// <param name="isDirected">true면 방향 그래프, false면 무방향 그래프</param>
	explicit MatrixGraph(int vertexCount, bool isDirected = false);

	/// <summary>
	/// 간선을 추가한다. 이미 있으면 가중치를 덮어쓴다
	/// </summary>
	/// <param name="from">출발 정점</param>
	/// <param name="to">도착 정점</param>
	/// <param name="weight">가중치</param>
	void AddEdge(int from, int to, int weight = 1);

	/// <summary>
	/// 간선을 제거한다. 없으면 아무 일도 하지 않는다
	/// </summary>
	/// <param name="from">출발 정점</param>
	/// <param name="to">도착 정점</param>
	void RemoveEdge(int from, int to);

	/// <summary>
	/// 간선이 있으면 true를 반환한다
	/// </summary>
	/// <param name="from">출발 정점</param>
	/// <param name="to">도착 정점</param>
	/// <returns></returns>
	bool HasEdge(int from, int to) const;

	/// <summary>
	/// 행렬을 출력한다. 간선이 없는 칸은 '.'으로 표시한다
	/// </summary>
	void Print() const;

private:
	/// <summary>
	/// m_matrix[from][to]는 가중치. 간선이 없으면 NO_EDGE
	/// </summary>
	std::vector<std::vector<int>> m_matrix;

	/// <summary>
	/// true면 방향 그래프
	/// </summary>
	bool m_isDirected;
};

