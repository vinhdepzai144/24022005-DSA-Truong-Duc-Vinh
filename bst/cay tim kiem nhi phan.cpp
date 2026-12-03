#include <iostream>
#include <queue>
#include <string>

using namespace std;

struct Node {
    int key;        // Khóa dữ liệu lưu tại nút
    Node* left;     // Con trỏ tới cây con trái (mọi khóa < key)
    Node* right;    // Con trỏ tới cây con phải (mọi khóa > key)
};

// Hàm cấp phát và khởi tạo một nút lá mới
Node* createNode(int key) {
    Node* newNode = new Node;
    newNode->key = key;
    newNode->left = nullptr;
    newNode->right = nullptr;
    return newNode;
}

Node* searchNode(Node* root, int key) {
    // Chạm tới nhánh rỗng (không thấy) hoặc gặp đúng nút chứa key -> dừng và trả về
    if (root == nullptr || root->key == key) {
        return root;
    }

    if (key < root->key) {
        return searchNode(root->left, key);  // Rẽ trái vì key nhỏ hơn nút hiện tại
    } else {
        return searchNode(root->right, key); // Rẽ phải vì key lớn hơn nút hiện tại
    }
}

Node* insertNode(Node* root, int key) {
    // Gặp vị trí rỗng thích hợp -> Tạo nút lá mới và trả về cho cha nối vào
    if (root == nullptr) {
        return createNode(key);
    }

    if (key < root->key) {
        // Chèn vào cây con trái và cập nhật lại liên kết trái của root
        root->left = insertNode(root->left, key);
    } else if (key > root->key) {
        // Chèn vào cây con phải và cập nhật lại liên kết phải của root
        root->right = insertNode(root->right, key);
    }
    // Nếu key == root->key: Đã tồn tại khóa này, giữ nguyên không chèn trùng

    return root; // Trả về nút hiện tại để giữ liên kết với cha ở tầng trên
}

Node* findMin(Node* root) {
    while (root != nullptr && root->left != nullptr) {
        root = root->left;
    }
    return root;
}

Node* removeNode(Node* root, int key) {
    if (root == nullptr) {
        return nullptr; // Không tìm thấy khóa cần xóa
    }

    // Bước 1: Đi tìm nút chứa key cần xóa
    if (key < root->key) {
        root->left = removeNode(root->left, key);
    } else if (key > root->key) {
        root->right = removeNode(root->right, key);
    } else {
        // Bước 2: Đã tìm thấy nút cần xóa (root->key == key)

        // Xử lý gộp TH1 (0 con) và TH2 (chỉ có 1 con):
        if (root->left == nullptr) {
            Node* rightChild = root->right; // Có thể là nullptr (TH1) hoặc con phải (TH2)
            delete root;
            return rightChild;              // Trả về để cha nối thẳng xuống rightChild
        }
        if (root->right == nullptr) {
            Node* leftChild = root->left;   // Chỉ có con trái (TH2)
            delete root;
            return leftChild;               // Trả về để cha nối thẳng xuống leftChild
        }

        // TH3: Nút có ĐỦ 2 CON
        // 3.1. Tìm In-order Successor (phần tử nhỏ nhất của cây con phải)
        Node* successor = findMin(root->right);

        // 3.2. Đè khóa của Successor lên nút hiện tại
        root->key = successor->key;

        // 3.3. Xóa nút Successor dư thừa bên nhánh phải (nó không có con trái -> TH1/TH2)
        root->right = removeNode(root->right, successor->key);
    }

    return root;
}

void preOrder(Node* root) {
    if (root == nullptr) return;
    cout << root->key << " ";
    preOrder(root->left);
    preOrder(root->right);
}

// 4.2. Trung thứ tự - In-order (LNR: Trái -> Gốc -> Phải) -> LUÔN RA DÃY TĂNG DẦN!
void inOrder(Node* root) {
    if (root == nullptr) return;
    inOrder(root->left);
    cout << root->key << " ";
    inOrder(root->right);
}

// 4.3. Hậu thứ tự - Post-order (LRN: Trái -> Phải -> Gốc)
void postOrder(Node* root) {
    if (root == nullptr) return;
    postOrder(root->left);
    postOrder(root->right);
    cout << root->key << " ";
}

// Giải phóng toàn bộ bộ nhớ cây khi kết thúc chương trình (duyệt Post-order)
void destroyTree(Node*& root) {
    if (root == nullptr) return;
    destroyTree(root->left);
    destroyTree(root->right);
    delete root;
    root = nullptr;
}

int main() {
  
}
