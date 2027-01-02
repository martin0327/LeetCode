class CBTInserter {
public:
    TreeNode* root;
    int sz = 0;
    CBTInserter(TreeNode* root) {
        this->root = root;
        function<void(TreeNode*)> f = [&] (TreeNode* v) {
            if (!v) return;
            sz++;
            f(v->left);
            f(v->right);
        };
        f(root);
    }
    
    int insert(int val) {
        sz++;
        vector<int> a;
        int n = sz, ret = -1;
        while (n > 1) {
            a.push_back(n&1);
            n >>= 1;
        }
        auto v = root;
        while (a.size()) {
            if (a.size() == 1) {
                ret = v->val;
                if (a.back()) {
                    v->right = new TreeNode(val);
                }
                else v->left = new TreeNode(val);
            }
            else {
                v = a.back() ? v->right : v->left;
            }
            a.pop_back();
        }
        return ret;
    }
    
    TreeNode* get_root() {
        return root;
    }
};