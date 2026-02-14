#include <iostream>
#include <queue>
#include <vector>
using namespace std;

class Node {
public:
	int data;
	Node* left, * right;
	Node(int value) {
		data = value;
		left = right = NULL;
	}
};

// Итеративный метод для выполнения обхода порядка уровней
vector<vector<int>> levelOrder(Node* root) {
	if (root == nullptr)
		return {};
	queue<Node*> q; // Создаём пустую очередь для обхода порядка уровней
	vector<vector<int>> res;
	q.push(root); // Поставить корень в очередь
	int currLevel = 0;
	while (!q.empty()) {
		int len = q.size();
		res.push_back({});

		for (int i = 0; i < len; i++) {
			Node* node = q.front(); // Добавить в начало очереди и удалить из очереди
			q.pop();
			res[currLevel].push_back(node->data);
			if (node->left != nullptr) // Поставить в очередь левого потомка
				q.push(node->left);
			if (node->right != nullptr) // Поставить в очередь правого потомка
				q.push(node->right);
		}
		currLevel++;
	}
	return res;
}

int main() {
	setlocale(LC_ALL, "Russian");

	cout << "      5            \n"
		<< "     /  \\          \n"
		<< "    12   13         \n"
		<< "   /  \\    \\     \n"
		<< "  7    14   2      \n"
		<< " / \\  /  \\  / \\ \n"
		<< "17 23 27 3  8  11  \n";

	Node* root = new Node(5);
	root->left = new Node(12);
	root->right = new Node(13);

	root->left->left = new Node(7);
	root->left->right = new Node(14);

	root->right->right = new Node(2);

	root->left->left->left = new Node(17);
	root->left->left->right = new Node(23);

	root->left->right->left = new Node(27);
	root->left->right->right = new Node(3);

	root->right->right->left = new Node(8);
	root->right->right->right = new Node(11);

	vector<vector<int>> res = levelOrder(root);
	cout << "\nОбход в ширину (BFS.2.0) - ";
	for (vector<int> level : res) {
		for (int val : level) {
			cout << val << " ";
		}
		//cout << endl;
	}
	return 0;
}