#include <iostream>
#include <vector>

using namespace std;

struct TreeNode{
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(): val(-1), left(nullptr), right(nullptr){};
    TreeNode(int x): val(x), left(nullptr), right(nullptr){};
    TreeNode(int x,TreeNode* l,TreeNode* r): val(x),left(l), right(r){};
};

TreeNode* TreeInsert(TreeNode* root, int val){
    if(root == nullptr) return new TreeNode(val);

    if(val < root->val) root->left = TreeInsert(root->left, val);
    else root->right = TreeInsert(root->right, val);

    return root;
}

TreeNode* buildTree(vector<int> data){
    if(data.empty()) return nullptr;

    TreeNode* root = nullptr;
    for(int i = 0; i < data.size() ; i++){
        root = TreeInsert(root, data[i]);
    }

    return root;
}

void kthLargest(TreeNode* root, int& cnt, int& result){
    if(root == nullptr || cnt <= 0) return;

    kthLargest(root->right, cnt, result);

    cnt--;
    if(cnt == 0){
        result = root->val;
        return;
    }

    kthLargest(root->left, cnt, result);
}

void deleteTree(TreeNode* root){
    if(root == nullptr) return;

    deleteTree(root->left);
    deleteTree(root->right);

    delete root;
    root = nullptr;
}

int main(){
    vector<int> data;
    for(int i = 0; i < 7 ;i++){
        int tmp;
        cin >> tmp;
        data.push_back(tmp);
    }

    TreeNode* root = buildTree(data);

    int result = -1;
    int cnt;
    cin >> cnt;
    kthLargest(root, cnt, result);

    cout << result << endl;

    deleteTree(root);

    return 0;
}