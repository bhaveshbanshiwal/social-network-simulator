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
