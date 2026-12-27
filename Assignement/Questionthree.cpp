#include <utility>

/*
    Threaded Binary Search Tree (TBST)
    ----------------------------------
    Each node replaces null child pointers with threads to its inorder predecessor
    or successor. This allows traversal without recursion or a stack.

    left_th = true  → left pointer is a thread (points to inorder predecessor)
    right_th = true → right pointer is a thread (points to inorder successor)
    left_th = false/right_th = false → real children exist
*/

struct Tbst {

    /* Node structure representing a single element in the threaded tree */
    struct Node {
        int key;
        Node *l, *r;
        bool left_th, right_th;
        Node(int k): key(k), l(nullptr), r(nullptr), left_th(true), right_th(true) {}
    };

    Node* Header;  

    /* Constructor: creates an empty tree with a sentinel header node */
    Tbst() {
        Header = new Node(0);
        Header->l = Header->r = Header;
        Header->left_th = Header->right_th = true;
    }

    /* Navigation helpers used for traversing threaded connections */
    static Node* leftMost(Node* x) { while (x && !x->left_th) x = x->l; return x; }
    static Node* rightMost(Node* x){ while (x && !x->right_th) x = x->r; return x; }
    static Node* succ(Node* x){ return x->right_th ? x->r : leftMost(x->r); }
    static Node* pred(Node* x){ return x->left_th ? x->l : rightMost(x->l); }

    /* Insert a new key into the threaded tree (duplicates ignored) */
    bool insert(int k){
        if (Header->l == Header && Header->left_th) {
            Node* newNode = new Node(k);
            newNode->l = newNode->r = Header;
            Header->l = newNode; Header->left_th = false;
            return true;
        }

        Node* curr_node = Header->l;
        while (true) {
            if (k == curr_node->key) return false;
            if (k < curr_node->key) {
                if (!curr_node->left_th) curr_node = curr_node->l;
                else {
                    Node* newNode = new Node(k);
                    newNode->l = curr_node->l; newNode->r = curr_node;
                    curr_node->l = newNode; curr_node->left_th = false;
                    if (newNode->l && newNode->l->right_th && newNode->l->r == curr_node) newNode->l->r = newNode;
                    return true;
                }
            } else {
                if (!curr_node->right_th) curr_node = curr_node->r;
                else {
                    Node* newNode = new Node(k);
                    newNode->r = curr_node->r; newNode->l = curr_node;
                    curr_node->r = newNode; curr_node->right_th = false;
                    if (newNode->r && newNode->r->left_th && newNode->r->l == curr_node) newNode->r->l = newNode;
                    return true;
                }
            }
        }
    }

    /* Internal remove: deletes a node with ≤ 1 real child and maintains threading */
    void remove(Node* targ_node, Node* px){
        Node *pr = pred(targ_node), *su = succ(targ_node);

        if (targ_node->left_th && targ_node->right_th){
            if (px == Header) { Header->l = Header; Header->left_th = true; }
            else if (!px->left_th && px->l == targ_node) { px->left_th = true; px->l = pr; }
            else { px->right_th = true; px->r = su; }
            if (pr && pr->right_th && pr->r == targ_node) pr->r = su;
            if (su && su->left_th && su->l == targ_node) su->l = pr;
            delete targ_node; return;
        }

        if (!targ_node->left_th && targ_node->right_th){
            Node* curr_node = targ_node->l;
            if (px == Header) Header->l = curr_node;
            else if (!px->left_th && px->l == targ_node) px->l = curr_node;
            else px->r = curr_node;
            Node* rm = rightMost(curr_node);
            if (rm && rm->right_th && rm->r == targ_node) rm->r = su;
            if (su && su->left_th && su->l == targ_node) su->l = rm;
            delete targ_node; return;
        }

        if (targ_node->left_th && !targ_node->right_th){
            Node* curr_node = targ_node->r;
            if (px == Header) Header->l = curr_node;
            else if (!px->left_th && px->l == targ_node) px->l = curr_node;
            else px->r = curr_node;
            Node* lm = leftMost(curr_node);
            if (lm && lm->left_th && lm->l == targ_node) lm->l = pr;
            if (pr && pr->right_th && pr->r == targ_node) pr->r = lm;
            delete targ_node; return;
        }
    }

    /* Public remove: deletes a node by key while preserving threading */
    bool remove(int k){
        Node *px = Header, *targ_node = Header->l;

        while (targ_node && targ_node != Header){
            if (k == targ_node->key) break;
            if (k < targ_node->key){
                if (targ_node->left_th) targ_node = nullptr;
                else { px = targ_node; targ_node = targ_node->l; }
            } else {
                if (targ_node->right_th) targ_node = nullptr;
                else { px = targ_node; targ_node = targ_node->r; }
            }
        }
        if (!targ_node || targ_node == Header) return false;

        if (!targ_node->left_th && !targ_node->right_th){
            Node *parent_succ = targ_node, *succ_node = targ_node->r;
            while (!succ_node->left_th) { parent_succ = succ_node; succ_node = succ_node->l; }
            std::swap(targ_node->key, succ_node->key);
            remove(succ_node, parent_succ);
            return true;
        }

        remove(targ_node, px);
        return true;
    }
};
