#include <iostream>
#include <vector>
using namespace std;

// Структура узлов для дерева
class Node {
public:
	int data;
	vector<Node*> children;

	Node(int x) {
		data = x;
	}
};

// Функция добавления дочернего элемента
void addChild(Node* parent, Node* child) {
	parent->children.push_back(child);
}

// Функция для печати родителей каждого узла
void printParents(Node* node, Node* parent) {
	if (parent == nullptr)
		cout << node->data << " -> NULL" << endl;
	else
		cout << node->data << " -> " << parent->data << endl;

	for (auto child : node->children)
		printParents(child, node);
}

// Функция для печати дочерних элементов каждого узла
void printChildren(Node* node) {
	cout << node->data << " -> ";
	for (auto child : node->children)
		cout << child->data << " ";
	cout << endl;

	for (auto child : node->children)
		printChildren(child);
}

// Функция для печати листовых узлов
void printLeafNodes(Node* node) {
	if (node->children.empty()) {
		cout << node->data << " ";
		return;
	}
	for (auto child : node->children)
		printLeafNodes(child);
}

// Функция для печати степеней каждого узла
void printDegrees(Node* node, Node* parent) {
	int degree = node->children.size();
	if (parent != nullptr)
		degree++;
	cout << node->data << " -> " << degree << endl;

	for (auto child : node->children)
		printDegrees(child, node);
}

int main() {
	setlocale(LC_ALL, "Russian");
	// Создание узлов
	Node* root = new Node(1); Node* n2 = new Node(2); Node* n3 = new Node(3);
	Node* n4 = new Node(4); Node* n5 = new Node(5);
	// Построение дерева
	addChild(root, n2); addChild(root, n3);
	addChild(n2, n4); addChild(n2, n5);

	cout << "Родители каждого узла:" << endl;
	printParents(root, nullptr);

	cout << "Дочерние элементы каждого узла:" << endl;
	printChildren(root);

	cout << "Листовые узлы: ";
	printLeafNodes(root);
	cout << endl;

	cout << "Степени узлов:" << endl;
	printDegrees(root, nullptr);

	return 0;
}