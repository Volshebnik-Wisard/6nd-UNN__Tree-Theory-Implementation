#include <iostream>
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

void levelOrderRec(Node* root, int level, vector<vector<int>>& res) {
	if (root == nullptr) return;
	// При необходимости добавляем новый уровень к результату
	if (res.size() <= level)
		res.push_back({});
	// Добавить данные текущего узла на соответствующий уровень
	res[level].push_back(root->data);
	// Повторяем для левых и правых потомков
	levelOrderRec(root->left, level + 1, res);
	levelOrderRec(root->right, level + 1, res);
}

// Функция для выполнения обхода уровней
vector<vector<int>> levelOrder(Node* root) {
	// Сохраняет результат уровень за уровнем
	vector<vector<int>> res;
	levelOrderRec(root, 0, res);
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
	cout << "\nОбход в ширину (BFS) - ";
	for (vector<int> level : res) {
		for (int val : level) {
			cout << val << " ";
		}
		//cout << endl;
	}

	return 0;
}