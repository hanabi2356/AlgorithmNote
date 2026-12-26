#pragma once

//BST의 노드. 값과 왼쪽/오른쪽 자식 포인터를 가진다
struct Node
{
	int data;
	Node* left;
	Node* right;

	//자식이 없는 새 노드를 생성한다
	//value: 노드에 저장할 정수 값
	explicit Node(int value) : data(value), left(nullptr), right(nullptr){}
};
class BST
{
public:
	/// <summary>
	/// 빈 트리를 생성한다
	/// </summary>
	BST();

	/// <summary>
	/// 트리의 모든 노드를 해제한다
	/// </summary>
	~BST();

	//얕은 복사로 인한 이중 해제를 박기 위해 복사를 금지한다
	//other: 복사 대상 트리
	BST(const BST& other) = delete;
	BST& operator=(const BST& other) = delete;

	/// <summary>
	/// 값을 삽입한다. 중복 값은 무시
	/// </summary>
	/// <param name="value">삽입할 값</param>
	void Insert(int value);

	/// <summary>
	/// 값을 삭제한다. 값이 없으면 아무것도 하지 않는다
	/// </summary>
	/// <param name="value">삭제할 값</param>
	void Remove(int value);

	/// <summary>
	/// 값이 트리에 있으면 true를 반환한다
	/// </summary>
	/// <param name="value">찾을 값</param>
	bool Search(int value);

	/// <summary>
	/// 전위 순회 결과를 출력한다 (노드 -> 왼쪽 -> 오른쪽)
	/// </summary>
	void PreOrder() const;

	/// <summary>
	/// 중위 순회 결과를 출력한다 (왼쪽 -> 노드 -> 오른쪽)
	/// </summary>
	void InOrder() const;

	/// <summary>
	/// 후위 순회 결과를 출력한다 (왼쪽 -> 오른쪽 -> 노드)
	/// </summary>
	void PostOrder() const;

private:
	Node* m_root;

	/// <summary>
	/// 재귀로 값을 삽입
	/// </summary>
	/// <param name="node">현재 서브트리의 루트</param>
	/// <param name="value">삽입할 값</param>
	/// <returns>갱신된 서브트리의 루트</returns>
	Node* Insert(Node* node, int value);

	/// <summary>
	/// 재귀로 값을 삭제
	/// </summary>
	/// <param name="node">현재 서브트리의 루트</param>
	/// <param name="value">삭제할 값</param>
	/// <returns>갱신된 서브트리의 루트</returns>
	Node* Remove(Node* node, int value);

	/// <summary>
	/// 서브트리에서 가장 작은 값을 가진 노드를 반환한다
	/// </summary>
	/// <param name="node">서브트리의 루트 (nullptr이 아니어야 함)</param>
	/// <returns>서브트리에서 가장 작은 값</returns>
	Node* FindMin(Node* node) const;

	/// <summary>
	/// 전위 순회을 재귀로 수행
	/// </summary>
	/// <param name="node">현재 서브트리의 루트</param>
	void PreOrder(const Node* node) const;

	/// <summary>
	/// 중위 순회를 재귀로 수행
	/// </summary>
	/// <param name="node">현재 서브트리의 루트</param>
	void InOrder(const Node* node) const;

	/// <summary>
	/// 후위 순회를 재귀로 수행
	/// </summary>
	/// <param name="node">현재 서브트리의 루트</param>
	void PostOrder(const Node* node) const;

	/// <summary>
	/// 서브트리의 모든 노드를 해제한다
	/// </summary>
	/// <param name="node">해제할 서브트리의 루트</param>
	void Clear(Node* node);
};

