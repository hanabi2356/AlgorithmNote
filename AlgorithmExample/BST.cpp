#include "BST.h"
#include <iostream>
#include "Heap.h"

BST::BST() : m_root(nullptr)
{
}

BST::~BST()
{
    Clear(m_root);
}



void BST::Insert(int value)
{
    m_root = Insert(m_root, value);
}



Node* BST::Insert(Node* node, int value)
{
    if (node == nullptr) return new Node(value);

    //삽입할 값이 현재 노드의 값보다 작으면 왼쪽 크면 오른쪽으로 재귀한다
    if (value < node->data) 
    {
        node->left = Insert(node->left, value);
    }
    else if (value > node->data)
    {
        node->right = Insert(node->right, value);
    }

    return node; //중복 값이면 변경 없이 그대로 반환
}

void BST::Remove(int value)
{
    m_root = Remove(m_root, value);
}


// 삭제할 노드를 찾은 뒤 자식 수(0, 1, 2개)에 따라 처리한다.
Node* BST::Remove(Node* node, int value)
{
    if (node == nullptr) return nullptr;

    if (value < node->data)
    {
        node->left = Remove(node->left, value);
    }
    else if (value > node->data)
    {
        node->right = Remove(node->right, value);
    }
    else
    {
        //자식이 없거나 1개인 경우: 남은 자식(또는 nullptr)을 부모에 연결
        if (node->left == nullptr || node->right == nullptr)
        {
            Node* child = (node->left != nullptr) ? node->left : node->right;
            delete node;
            return child;
        }

        //자식이 2개: 후속자의 값을 복사하고 후속자 노드를 삭제
        Node* successor = FindMin(node->right);
        node->data = successor->data;
        node->right = Remove(node->right, successor->data);
    }

    return node;
}

// 가장 작은 값은 항상 왼쪽 끝에 있으므로 왼쪽으로 계속 이동한다.
Node* BST::FindMin(Node* node) const
{
    while (node->left != nullptr)
    {
        node = node->left;
    }
    return node;
}

bool BST::Search(int value)
{
    const Node* current = m_root;

    while (current != nullptr)
    {
        if (value == current->data) return true;

        current = (value < current->data) ? current->left : current->right;
    }
    return false;
}

void BST::PreOrder() const
{
    PreOrder(m_root);
    std::cout << '\n';
}

void BST::PreOrder(const Node* node) const
{
    if (node == nullptr) return;

    std::cout << node->data << ' ';
    PreOrder(node->left);
    PreOrder(node->right);
}

void BST::InOrder() const
{
    InOrder(m_root);
    std::cout << '\n';
}

void BST::InOrder(const Node* node) const
{
    if (node == nullptr) return;

    InOrder(node->left);
    std::cout << node->data << ' ';
    InOrder(node->right);
}

void BST::PostOrder() const
{
    PostOrder(m_root);
    std::cout << '\n';
}

void BST::PostOrder(const Node* node) const
{
    if (node == nullptr) return;

    PostOrder(node->left);
    PostOrder(node->right);
    std::cout << node->data << ' ';
}

//자식을 먼저 해제해야 하므로 후위 순회 순서로 삭제한다
void BST::Clear(Node* node)
{
    if (node == nullptr) return;

    Clear(node->left);
    Clear(node->right);
    delete node;
}

int main()
{
    BST tree;

    for (int value : { 50, 30, 70, 20, 40, 60, 80 })
        tree.Insert(value);

    tree.PreOrder();   // 50 30 20 40 70 60 80
    tree.InOrder();    // 20 30 40 50 60 70 80
    tree.PostOrder();  // 20 40 30 60 80 70 50

    std::cout << std::boolalpha << tree.Search(40) << '\n'; // true

    tree.Remove(50);   // 자식이 2개인 루트 삭제 -> 후속자 60이 루트가 됨
    tree.PreOrder();   // 60 30 20 40 70 80

    return 0;
}