#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

class Solution {
public:
    /**
     * 代码中的类名、方法名、参数名已经指定，请勿修改，直接返回方法规定的值即可
     *
     * 
     * @param root TreeNode类 
     * @return TreeNode类
     */


    int getHeight(TreeNode* root,unordered_map<TreeNode*,int>& node2h){
        if(node2h.find(root)!=node2h.end()){
            return node2h[root];
        }   

        if(root->left==nullptr && root->right==nullptr){
            node2h[root] = 1;
            return 1;
        }

        if(root->left && root->right){
            node2h[root] = 1+max(getHeight(root->left,node2h),getHeight(root->right,node2h));
            return node2h[root];
        }else if(root->left && !root->right){
            node2h[root] = 1+getHeight(root->left,node2h);
            return node2h[root];
        }else{
            node2h[root] = 1+getHeight(root->right,node2h);
            return node2h[root];
        }
    }

    TreeNode* makeCompleteTree(TreeNode* root) {
        // write code here

        deque<TreeNode*> q;
        q.push_back(root);
        unordered_map<TreeNode*,int> node2h;
        int _ = getHeight(root,node2h);

        vector<TreeNode*> layer;

        while(!q.empty()){
            TreeNode* cur = q[0];
            q.pop_front();

            auto dummy0 = new TreeNode(-1);
            auto dummy1 = new TreeNode(-1);
            if(node2h[cur]==3){
                if(!cur->left){
                    layer.push_back(dummy0);
                }else{
                    layer.push_back(cur->left);
                }
                if(!cur->right){
                    layer.push_back(dummy1);
                }else{
                    layer.push_back(cur->right);
                }
            }

            if(cur->left){
                q.push_back(cur->left);
            }else{
                if(node2h[cur]>=3){
                    cur->left = dummy0;
                    
                }
            }
            if(cur->right){
                q.push_back(cur->right);
            }else{
                if(node2h[cur]>=3){
                    cur->right = dummy1;
                    
                }
            }
        }

        int end = 0;
        for(auto x:layer){
            if(x->val==-1 || (x->left || x->right)){
                end++;
            }
        }

        // cout<<end<<endl;
        //end-1的那个TreeNode是最后一个有孩子的节点
        for(int i=0;i<=end-1;i++){
            if(i==end-1){
                if(layer[i]->left && !layer[i]->right){
                    continue;
                }else if(!layer[i]->left && layer[i]->right){
                    layer[i]->left = new TreeNode(1);
                }else if(!layer[i]->left && !layer[i]->right){
                    continue;
                }
            }else{
                if(!layer[i]->left){
                    layer[i]->left = new TreeNode(1);
                }
                if(!layer[i]->right){
                    layer[i]->right = new TreeNode(1);
                }
            }
        }

        deque<TreeNode*> q2;
        q2.push_back(root);
        while(!q2.empty()){
            TreeNode* cur = q2[0];
            q2.pop_front();
            if(cur->val==1){
                cur->val = 1;
            }
            if(cur->left){
                q2.push_back(cur->left);
            }
            if(cur->right){
                q2.push_back(cur->right);
            }
        }



        return root;
    }
};

int main() {
    Solution s;
    TreeNode* root = new TreeNode(1);
    root->right = new TreeNode(1);
    root->right->left = new TreeNode(1);

    s.makeCompleteTree(root);

    // Print the tree in level order to verify the result
    deque<TreeNode*> q;
    q.push_back(root);
    while (!q.empty()) {
        TreeNode* cur = q.front();
        q.pop_front();
        cout << cur->val << " ";
        if (cur->left) q.push_back(cur->left);
        if (cur->right) q.push_back(cur->right);
    }
    cout << endl;

    return 0;
}