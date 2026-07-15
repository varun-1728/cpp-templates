#include<bits/stdc++.h>
using namespace std;

#define int long long
#define endl "\n"

bool TestCases = false;

struct Node {
    int val;
    Node* parent = NULL;
    Node* left = NULL; Node* right = NULL;
    int height = 1;
};

class avltree {
    Node* head = NULL;

    int getheight(Node* node) {
        if(node==NULL) return 0;
        return node->height;
    }

    int status(Node* n1,Node* n2) {
        if(n1->val>n2->val) return 0;
        return 1;
    }

    void assign(Node* node) {
        if(node->parent) {
            if(status(node->parent,node)) {
                node->parent->right = node;
            }else {
                node->parent->left = node;
            }
        }else {
            head = node;
        }
    }

    void ll(Node* node) {
        Node* a = node; Node* b = node->left; Node* c = node->left->left;
        if(b->right) b->right->parent = a;
        a->left = b->right;
        b->right = a;
        b->parent = a->parent;
        a->parent = b;
        assign(b);
        a->height = max(getheight(a->left),getheight(a->right))+1;
        b->height = max(getheight(b->left),getheight(b->right))+1;
    }

    void lr(Node* node) {
        Node* a = node; Node* b = node->left; Node* c = node->left->right;
        if(c->left) c->left->parent = b;
        if(c->right) c->right->parent = a;
        c->parent = a->parent;
        a->parent = c;
        b->parent = c;
        a->left = c->right;
        b->right = c->left;
        c->left = b;
        c->right = a;
        assign(c);
        a->height = max(getheight(a->left),getheight(a->right))+1;
        b->height = max(getheight(b->left),getheight(b->right))+1;
        c->height = max(getheight(c->left),getheight(c->right))+1;
    }

    void rl(Node* node) {
        Node* a = node; Node* b = node->right; Node* c = node->right->left;
        if(c->right) c->right->parent = b;
        if(c->left) c->left->parent = a;
        c->parent = a->parent;
        a->parent = c;
        b->parent = c;
        a->right = c->left;
        b->left = c->right;
        c->right = b;
        c->left = a;
        assign(c);
        a->height = max(getheight(a->left),getheight(a->right))+1;
        b->height = max(getheight(b->left),getheight(b->right))+1;
        c->height = max(getheight(c->left),getheight(c->right))+1;
    }

    void rr(Node* node) {
        Node* a = node; Node* b = node->right; Node* c = node->right->right;
        if(b->left) b->left->parent = a;
        a->right = b->left;
        b->left = a;
        b->parent = a->parent;
        a->parent = b;
        assign(b);
        a->height = max(getheight(a->left),getheight(a->right))+1;
        b->height = max(getheight(b->left),getheight(b->right))+1;
    }

    public:

    void insert(int x) {
        if(head==NULL) {
            head = new Node({x});
            return;
        }
        stack<Node*> st;
        st.push(head);
        {
            Node* cur = head;
            while(true) {
                if(cur->val>x) {
                    if(cur->left==NULL) {
                        cur->left = new Node({x});
                        cur->left->parent = cur;
                        st.push(cur->left);
                        break;
                    }else {
                        st.push(cur->left);
                        cur = cur->left;
                    }
                }else if(cur->val<x) {
                    if(cur->right==NULL) {
                        cur->right = new Node({x});
                        cur->right->parent = cur;
                        st.push(cur->right);
                        break;
                    }else {
                        st.push(cur->right);
                        cur = cur->right;
                    }
                }
            }
        }
        bitset<2> bs("00");
        while(st.size()) {
            Node* node = st.top(); st.pop();
            int lh = getheight(node->left); int rh = getheight(node->right);
            node->height = max(lh,rh)+1;
            int bf = abs(lh-rh);
            if(bf>1) {
                if(bs[0]==0) {
                    if(bs[1]==0) {
                        ll(node);
                    }else {
                        lr(node);
                    }
                }else {
                    if(bs[1]==0) {
                        rl(node);
                    }else {
                        rr(node);
                    }
                }
            }
            if(node->parent) {
                bs<<=1; bs[0] = status(node->parent,node);
            }
        }
    }

    Node* find(int x) {
        Node* cur = head;
        while(true) {
            if(cur==NULL) return NULL;
            if(cur->val==x) return cur;
            if(cur->val>x) cur = cur->left;
            else cur = cur->right; 
        }
        return NULL;
    }

    void erase(int x) {
        stack<Node*> st;
        {
            Node* cur = head;
            while(true) {
                if(cur==NULL) break;
                st.push(cur);
                if(cur->val==x) break;
                if(cur->val>x) cur = cur->left;
                else cur = cur->right;
            }
        }
        if(st.empty() || st.top()->val!=x) return;
        Node* node = st.top(); st.pop();
        if(node->left==NULL && node->right==NULL) {
            if(node->parent) {
                if(status(node->parent,node)) {
                    node->parent->right = NULL;
                }else {
                    node->parent->left = NULL;
                }
            }else {
                head = NULL;
            }
            delete node;
        }else if(node->left==NULL) {
            node->right->parent = node->parent;
            assign(node->right);
            delete node;
        }else if(node->right==NULL) {
            node->left->parent = node->parent;
            assign(node->left);
            delete node;
        }else {
            Node* cur = node->left;
            queue<Node*> q;
            while(cur->right) {
                q.push(cur);
                cur = cur->right;
            } 
            if(cur==node->left) {
                cur->right = node->right;
                cur->parent = node->parent;
                if(cur->right) cur->right->parent = cur;
                assign(cur);
                st.push(cur);
                delete node;
            }else {
                if(cur->left) cur->left->parent = cur->parent;
                cur->parent->right = cur->left;
                cur->left = node->left; cur->right = node->right;
                cur->parent = node->parent;
                assign(cur);
                if(cur->left) cur->left->parent = cur;
                if(cur->right) cur->right->parent = cur;
                st.push(cur);
                delete node;
            }
            while(q.size()) {
                st.push(q.front()); q.pop();
            }
        }
        while(st.size()) {
            Node* cur = st.top(); st.pop();
            int lh = getheight(cur->left); 
            int rh = getheight(cur->right);
            cur->height = max(lh,rh)+1;
            if(lh-rh>1) {
                if(getheight(cur->left->left)>=getheight(cur->left->right)) {
                    ll(cur);
                }else {
                    lr(cur);
                }
            }else if(rh-lh>1) {
                if(getheight(cur->right->right)>=getheight(cur->right->left)) {
                    rr(cur);
                }else {
                    rl(cur);
                }
            }
        }
    }

};

void solve()
{

}

signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    int t = 1;
    if(TestCases)
    {
        cin >> t;
    }

    while(t--)
    {
        solve();
    }
}