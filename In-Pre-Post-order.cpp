#include <iostream>
#include <vector>
#include <stack>
using namespace std;

//Структура узла
class Node {
public:
	int data;
	Node* left;
	Node* right;

	Node(int x) {
		data = x;
		left = right = NULL;
	}
};

void preOrder(Node* node, vector<int>& res) {
	if (node == nullptr)
		return;
	res.push_back(node->data); // Посещаем текущий узел
	preOrder(node->left, res); // Обходим левое поддерево
	preOrder(node->right, res); // Обходим правое поддерево
}
void inOrder(Node* node, vector<int>& res) {
	if (node == nullptr)
		return;
	inOrder(node->left, res); // Обходим левое поддерево
	res.push_back(node->data); // Посещаем текущий узел
	inOrder(node->right, res); // Обходим правое поддерево 
}
void postOrder(Node* node, vector<int>& res)
{
	if (node == nullptr)
		return;
	postOrder(node->left, res);// Обходим левое поддерево
	postOrder(node->right, res);// Обходим правое поддерево 
	res.push_back(node->data);// Посещаем текущий узел
}

void Reverse_preOrder(Node* node, vector<int>& res) {
	if (node == nullptr)
		return;
	res.push_back(node->data); // Посещаем текущий узел
	Reverse_preOrder(node->right, res); // Обходим правое поддерево
	Reverse_preOrder(node->left, res); // Обходим левое поддерево
}
void Reverse_inOrder(Node* node, vector<int>& res) {
	if (node == nullptr)
		return;
	Reverse_inOrder(node->right, res); // Обходим правое поддерево 
	res.push_back(node->data); // Посещаем текущий узел
	Reverse_inOrder(node->left, res); // Обходим левое поддерево
}
void Reverse_postOrder(Node* node, vector<int>& res)
{
	if (node == nullptr)
		return;
	Reverse_postOrder(node->right, res);// Обходим правое поддерево 
	Reverse_postOrder(node->left, res);// Обходим левое поддерево
	res.push_back(node->data);// Посещаем текущий узел
}

vector<int> inOrder_stack(Node* root) {
	vector<int> ans;
	stack<Node*> s;
	Node* curr = root;

	while (curr != nullptr || s.empty() == false) {

		// Reach the left most Node of the
		// curr Node
		while (curr != nullptr) {

			// Place pointer to a tree node on
			// the stack before traversing
			// the node's left subtree
			s.push(curr);
			curr = curr->left;
		}

		// Current must be NULL at this point
		curr = s.top();
		s.pop();

		ans.push_back(curr->data);

		// we have visited the node and its
		// left subtree.  Now, it's right
		// subtree's turn
		curr = curr->right;
	}

	return ans;
}

vector<int> preOrder_stack(Node* root) {
	vector<int> res;
	if (root == nullptr)
		return res;

	stack<Node*> s;
	s.push(root);

	while (!s.empty()) {
		Node* curr = s.top();
		s.pop();
		res.push_back(curr->data);

		if (curr->right != nullptr)
			s.push(curr->right);
		if (curr->left != nullptr)
			s.push(curr->left);
	}

	return res;
}

vector<int> postOrder_stack2(Node* root) {
	vector<int> result;
	if (root == nullptr) {
		return result;
	}

	// Create two stacks
	stack<Node*> stk1, stk2;

	// Push root to first stack
	stk1.push(root);
	Node* curr;

	// Run while first stack is not empty
	while (!stk1.empty()) {

		// Pop from s1 and push it to s2
		curr = stk1.top();
		stk1.pop();
		stk2.push(curr);

		// Push left and right children of the
		// popped node
		if (curr->left) {
			stk1.push(curr->left);
		}
		if (curr->right) {
			stk1.push(curr->right);
		}
	}

	// Collect all elements from second stack
	while (!stk2.empty()) {
		curr = stk2.top();
		stk2.pop();
		result.push_back(curr->data);
	}

	return result;
}

vector<int> PreOrder_morris(Node* node) {
	vector<int> res;

	while (node != nullptr) {
		if (node->left == nullptr) {
			res.push_back(node->data);
			node = node->right;
		}
		else {
			Node* curr = node->left;
			while (curr->right != nullptr && curr->right != node) {
				curr = curr->right;
			}

			if (curr->right == node) {
				curr->right = nullptr;
				node = node->right;
			}
			else {
				res.push_back(node->data);
				curr->right = node;
				node = node->left;
			}
		}
	}

	return res;
}

vector<int> inOrder_morris(Node* root) {
	vector<int> res;
	Node* curr = root;

	while (curr != nullptr) {
		if (curr->left == nullptr) {

			// If no left child, visit this node 
			// and go right
			res.push_back(curr->data);
			curr = curr->right;
		}
		else {

			// Find the inorder predecessor of curr
			Node* prev = curr->left;
			while (prev->right != nullptr &&
				prev->right != curr) {
				prev = prev->right;
			}

			// Make curr the right child of its 
			// inorder predecessor
			if (prev->right == nullptr) {
				prev->right = curr;
				curr = curr->left;
			}
			else {

				// Revert the changes made in 
				// the tree structure
				prev->right = nullptr;
				res.push_back(curr->data);
				curr = curr->right;
			}
		}
	}
	return res;
}

vector<int> postOrder_morris(Node* root) {
	vector<int> res;
	Node* current = root;

	while (current != NULL) {

		// If right child is null,
		// put the current node data
		// in res. Move to left child.
		if (current->right == NULL) {
			res.push_back(current->data);
			current = current->left;
		}
		else {
			Node* predecessor = current->right;
			while (predecessor->left != NULL && predecessor->left != current) {
				predecessor = predecessor->left;
			}

			// If left child doesn't point
			// to this node, then put in res
			// this node and make left
			// child point to this node
			if (predecessor->left == NULL) {
				res.push_back(current->data);
				predecessor->left = current;
				current = current->right;
			}

			// If the left child of inorder predecessor
			// already points to this node
			else {
				predecessor->left = NULL;
				current = current->left;
			}
		}
	}

	// reverse the res
	reverse(res.begin(), res.end());
	return res;
}


int main() {
	setlocale(LC_ALL, "Russian");
	cout << "       1      \n"
		<< "      /  \\    \n"
		<< "    2     3    \n"
		<< "   / \\     \\ \n"
		<< "  4   5     6  \n";

	Node* root = new Node(1);
	root->left = new Node(2);
	root->right = new Node(3);
	root->left->left = new Node(4);
	root->left->right = new Node(5);
	root->right->right = new Node(6);
	vector<int> res;
	preOrder(root, res);
	cout << "\nПрямой обход         (Pre-order, NLR)          - ";
	for (int node : res) cout << node << " "; res.clear();
	inOrder(root, res);
	cout << "\nЦентрированный обход (In-order, LNR)           - ";
	for (int node : res) cout << node << " "; res.clear();
	postOrder(root, res);
	cout << "\nОбратный обход       (Post-order, LRN)         - ";
	for (int node : res) cout << node << " "; res.clear();
	Reverse_preOrder(root, res);
	cout << "\n                     (Reverse pre-order, NRL)  - ";
	for (int node : res) cout << node << " "; res.clear();
	Reverse_inOrder(root, res);
	cout << "\n                     (Reverse in-order, RNL)   - ";
	for (int node : res) cout << node << " "; res.clear();
	Reverse_postOrder(root, res);
	cout << "\n                     (Reverse post-order, RLN) - ";
	for (int node : res) cout << node << " ";
	return 0;
}