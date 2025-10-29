#include <bits/stdc++.h>
using namespace std;

struct Node {
    string name;
    bool isAnd; 
    vector<vector<pair<Node*, int>>> children; 
    
    int heuristic;
    int cost;
    bool solved;

    Node(string n, bool isAndNode, int h) {
        name = n;
        isAnd = isAndNode;
        heuristic = h;
        cost = h;
        solved = false;
    }
};

void AOStar(Node* node) {
    if (node->solved) return;

    cout << "Expanding " << node->name << endl;

    int bestCost = INT_MAX;
    vector<pair<Node*, int>> bestChildSet;

    for (auto& childSet : node->children) {
        int setCost = 0;
        for (auto& child : childSet) {
            // use updated cost, not just heuristic
            setCost += child.second + child.first->cost;
        }
        if (setCost < bestCost) {
            bestCost = setCost;
            bestChildSet = childSet;
        }
    }

    node->cost = bestCost;

    // recursively expand best children
    for (auto& child : bestChildSet) {
        AOStar(child.first);
    }

    node->solved = true;
}


int main() {
   
    Node* A = new Node("A", false, 5);
    Node* B = new Node("B", true, 3); 
    Node* C = new Node("C", false, 2); 
    Node* D = new Node("D", false, 4);
    Node* E = new Node("E", false, 1);

    A->children.push_back({{B, 1}});
    A->children.push_back({{C, 1}});

    B->children.push_back({{D, 1}, {E, 1}});

    AOStar(A);

    cout << "Final cost of A = " << A->cost << endl;

    return 0;
}
