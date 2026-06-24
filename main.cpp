#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <algorithm>
#include <sstream>

using namespace std;

string toLower(string s) {
    string res = "";
    for(char c : s) res += tolower(c);
    return res;
}

struct Post {
    int id;
    string content;
};

struct AVLNode {
    Post data;
    int height;
    AVLNode* left;
    AVLNode* right;
};

class AVLTree {
    AVLNode* root;
    int height(AVLNode* n) { return n ? n->height : 0; }
    int getBalance(AVLNode* n) { return n ? height(n->left) - height(n->right) : 0; }
    AVLNode* rightRotate(AVLNode* y) {
        AVLNode* x = y->left;
        AVLNode* T2 = x->right;
        x->right = y;
        y->left = T2;
        y->height = max(height(y->left), height(y->right)) + 1;
        x->height = max(height(x->left), height(x->right)) + 1;
        return x;
    }
    AVLNode* leftRotate(AVLNode* x) {
        AVLNode* y = x->right;
        AVLNode* T2 = y->left;
        y->left = x;
        x->right = T2;
        x->height = max(height(x->left), height(x->right)) + 1;
        y->height = max(height(y->left), height(y->right)) + 1;
        return y;
    }
    AVLNode* insertNode(AVLNode* node, Post data) {
        if(!node) return new AVLNode{data, 1, nullptr, nullptr};
        if(data.id < node->data.id) node->left = insertNode(node->left, data);
        else if(data.id > node->data.id) node->right = insertNode(node->right, data);
        else return node;
        node->height = 1 + max(height(node->left), height(node->right));
        int balance = getBalance(node);
        if(balance > 1 && data.id < node->left->data.id) return rightRotate(node);
        if(balance < -1 && data.id > node->right->data.id) return leftRotate(node);
        if(balance > 1 && data.id > node->left->data.id) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
        if(balance < -1 && data.id < node->right->data.id) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }
        return node;
    }
    void getReverseInorder(AVLNode* node, vector<Post>& res, int& N) {
        if(!node || N == 0) return;
        getReverseInorder(node->right, res, N);
        if(N > 0 || N == -1) {
            res.push_back(node->data);
            if(N > 0) N--;
        }
        if(N == 0) return;
        getReverseInorder(node->left, res, N);
    }
public:
    AVLTree() : root(nullptr) {}
    void insert(Post data) { root = insertNode(root, data); }
    vector<Post> getRecent(int N) {
        vector<Post> res;
        int count = N;
        getReverseInorder(root, res, count);
        return res;
    }
};

struct User {
    string username;
    AVLTree posts;
    vector<string> friends;
};

unordered_map<string, User*> graph;

int main() {
    string line;
    int post_counter = 0;
    while(getline(cin, line)) {
        if(line.empty()) continue;
        stringstream ss(line);
        string cmd;
        ss >> cmd;
        if(cmd == "ADD_USER") {
            string u; ss >> u;
            u = toLower(u);
            if(graph.find(u) == graph.end()) {
                User* user = new User();
                user->username = u;
                graph[u] = user;
            }
        }
        else if(cmd == "ADD_FRIEND") {
            string u1, u2; ss >> u1 >> u2;
            u1 = toLower(u1); u2 = toLower(u2);
            if(graph.count(u1) && graph.count(u2)) {
                if(find(graph[u1]->friends.begin(), graph[u1]->friends.end(), u2) == graph[u1]->friends.end()) {
                    graph[u1]->friends.push_back(u2);
                    graph[u2]->friends.push_back(u1);
                }
            }
        } else if(cmd == "LIST_FRIENDS") {
            string u; ss >> u; u = toLower(u);
            if(graph.count(u)) {
                vector<string> f = graph[u]->friends;
                sort(f.begin(), f.end());
                for(string x : f) cout << x << "\n";
            }
        }
        else if(cmd == "SUGGEST_FRIENDS") {
            string u; int n; ss >> u >> n;
            u = toLower(u);
            if(graph.count(u) && n > 0) {
                unordered_map<string, int> mutual;
                unordered_set<string> is_friend;
                for(string f : graph[u]->friends) is_friend.insert(f);
                is_friend.insert(u);
                for(string f : graph[u]->friends) {
                    for(string fof : graph[f]->friends) {
                        if(is_friend.find(fof) == is_friend.end()) {
                            mutual[fof]++;
                        }
                    }
                }
                vector<pair<int, string>> candidates;
                for(auto it : mutual) candidates.push_back({it.second, it.first});
                sort(candidates.begin(), candidates.end(), [](pair<int, string>& a, pair<int, string>& b) {
                    if(a.first != b.first) return a.first > b.first;
                    return a.second < b.second;
                });
                int limit = min((int)candidates.size(), n);
                for(int i=0; i<limit; i++) cout << candidates[i].second << "\n";
            }
        }
        else if(cmd == "DEGREES_OF_SEPARATION") {
            string u1, u2; ss >> u1 >> u2;
            u1 = toLower(u1); u2 = toLower(u2);
            if(graph.count(u1) && graph.count(u2)) {
                unordered_map<string, int> dist;
                queue<string> q;
                q.push(u1);
                dist[u1] = 0;
                bool found = false;
                while(!q.empty()) {
                    string curr = q.front(); q.pop();
                    if(curr == u2) {
                        cout << dist[curr] << "\n";
                        found = true;
                        break;
                    }
                    for(string nxt : graph[curr]->friends) {
                        if(dist.find(nxt) == dist.end()) {
                            dist[nxt] = dist[curr] + 1;
                            q.push(nxt);
                        }
                    }
                }
                if(!found) cout << "-1\n";
            } else {
                cout << "-1\n";
            }
        }
        else if(cmd == "ADD_POST") {
            string u; ss >> u; u = toLower(u);
            string content;
            getline(ss, content);
            int first_quote = content.find('"');
            int last_quote = content.rfind('"');
            if(first_quote != string::npos && last_quote != string::npos && first_quote != last_quote) {
                content = content.substr(first_quote + 1, last_quote - first_quote - 1);
            }
            content = toLower(content);
            if(graph.count(u)) {
                graph[u]->posts.insert({post_counter++, content});
            }
        } else if(cmd == "OUTPUT_POSTS") {
            string u; int n; ss >> u >> n;
            u = toLower(u);
            if(graph.count(u)) {
                vector<Post> recent = graph[u]->posts.getRecent(n);
                for(Post p : recent) cout << p.content << "\n";
            }
        }
    }
    return 0;
}
