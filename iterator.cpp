#include <cassert>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <memory>
#include <queue>
// #include <coroutine>
// #include <generator>

using namespace std;

template <typename T>
class BinaryTree
{
public:
    class Node
    {
    public:
        T value;
        unique_ptr<Node> left;
        unique_ptr<Node> right;

        Node(T val, unique_ptr<Node> left, unique_ptr<Node> right) : 
            value{val},
            left{std::move(left)}, 
            right {std::move(right)} 
        {}
    };

private:
    unique_ptr<Node> root;

    unique_ptr<Node> insertRecursive(unique_ptr<Node> node, const T& value)
    {
        if (node == nullptr) 
        {
            return make_unique<Node>(value, nullptr, nullptr);
        }

        if (value < node->value)
        {
            node->left = insertRecursive(std::move(node->left), value);
        }
        else
        {
            node->right = insertRecursive(std::move(node->right), value);
        }

        return node;
    }

public:
    void insert(const T& value)
    {
        root = insertRecursive(std::move(root), value);
    }

    Node* const getRoot() const
    {
        return root.get();
    }
};

template <typename T>
class BFSIterator
{
    const BinaryTree<T>& tree;
    queue<typename BinaryTree<T>::Node*> bfs_q;

public:
    BFSIterator(const BinaryTree<T>& tree) : tree{tree}
    {
        if (tree.getRoot())
            bfs_q.push(tree.getRoot());
    }

    bool hasNext()
    {
        return !bfs_q.empty();
    }

    T getCurrent()
    {
        return bfs_q.front()->value;
    }

    void advance()
    {
        assert(hasNext());
        auto* node = bfs_q.front();
        bfs_q.pop();

        if (node->left != nullptr)
            bfs_q.push(node->left.get());
        if (node->right != nullptr)
            bfs_q.push(node->right.get());
    }
};

// Generators not available in Mac _/\_
// template <typename T>
// class PreOrderIterator
// {
//     const BinaryTree<T>& tree;

// public:
//     PreOrderIterator(const BinaryTree<T>& tree) : tree{tree}
//     {
//     }

//     generator<typename BinaryTree<T>::Node*> preorder_impl()
//     {

//     }
//     generator<typename BinaryTree<T>::Node*> preorder()
//     {
//         return preorder_impl(tree.getRoot());
//     }

//     bool hasNext()
//     {
//         return true;
//     }

//     int getCurrent()
//     {
//        return 0; 
//     }

//     void advance()
//     {

//     }
// };


int main()
{
    BinaryTree<int> tree;
    tree.insert(10);
    tree.insert(5);
    tree.insert(15);

    BFSIterator<int> bfs_iter(tree);
    while(bfs_iter.hasNext())
    {
        cout << bfs_iter.getCurrent() << " ";
        bfs_iter.advance();
    }
    cout << endl;

    // PreOrderIterator<int> preorder_iter(tree);
}