#include <iostream>
#include <stack>
#include <queue>

using namespace std;

class Node{
private:
    int value;
    Node* left;
    Node* right;
    Node* parent;
    int height;
    int balance;
public:
    Node(Node* p, int height) : value(0), left(nullptr), right(nullptr), parent(nullptr), height(0), balance(0){
        this -> parent = p;
        this -> height = height;
    }
    int getH() const{
        return this->height;
    }
    void setH(int h){
        this -> height = h;
    }
    void setParent(Node* p){
        this -> parent = p;
    }
    int getV() const{return this->value;}
    int getBal() const{return this->balance;}
    void setV(int val){this -> value = val;}
    void setL(Node* son){
        this -> left = son;
    }
    void setR(Node* son){
        this -> right = son;
    }
    Node* getL() const{
        return this -> left;
    }
    Node* getR() const{
        return this -> right;
    }
    Node* getP() const{
        return this -> parent;
    }
    void setBalance(int b){
        this -> balance = b;
    }
    void corrBalance(){
        int lh, rh;
        lh = rh = this -> getH();
        stack<Node*> s1;
        if(this->getL() != nullptr) s1.push(this->getL());
        while(!s1.empty()){
            Node* p = s1.top();
            s1.pop();
            if(p->getL() != nullptr) s1.push(p->getL());
            if(p->getR() != nullptr) s1.push(p->getR());
            if(p->getH() > lh) lh = p->getH();
        }
        if(this->getR() != nullptr) s1.push(this->getR());
        while(!s1.empty()){
            Node *p = s1.top();
            s1.pop();
            if(p->getL() != nullptr) s1.push(p->getL());
            if(p->getR() != nullptr) s1.push(p->getR());
            if(p->getH() > rh) rh = p->getH();
        }
        this->setBalance(lh - rh);
    }
};

int search(Node* root, int key);
void printTree(Node* root);

void balanceH(Node* root, int start){
    queue<Node*> q1;
    Node* buffer = nullptr;
    q1.push(root);
    q1.push(buffer);
    int cnt = 0;
    while(!q1.empty()){
        Node* x = q1.front();
        q1.pop();
        if(x == buffer){
            if(q1.empty()) return;
            else {
                q1.push(buffer);
                cnt++;
            }
        }
        else{
            x->setH(start + cnt);
            if(x->getR() != nullptr) q1.push(x->getR());
            if(x->getL() != nullptr) q1.push(x->getL());
        }
    }
}

Node* leftRot(Node* y, Node* x, Node *root){
    Node* temp = y->getL();
    x -> setR(temp);
    if(temp != nullptr) temp ->setParent(x);
    y -> setL(x);
    Node *parent = x -> getP();
    y -> setParent(parent);
    x -> setParent(y);
    balanceH(y, y->getH()-1);
    if(parent == nullptr) root = y;
    else{
        if(parent -> getR() == x) parent -> setR(y);
        else if(parent -> getL() == x) parent -> setL(y);
    }
    if(parent == nullptr) return y;
    else return root;
}

Node* rightRot(Node* y, Node* x, Node* root){
    Node *temp = y -> getR();
    x -> setL(temp);
    if(temp != nullptr) temp ->setParent(x);
    y -> setR(x);
    Node* parent = x -> getP();
    y -> setParent(parent);
    x ->setParent(y);
    balanceH(y, y->getH()-1);
    if(parent == nullptr) root = y;
    else{
        if(parent -> getR() == x) parent ->setR(y);
        else if(parent -> getL() == x) parent -> setL(y);
    }
    if(parent == nullptr) return y;
    else return root;
}

Node* insert(Node* root, int val){
    if(root == nullptr){
        Node* p = new Node(nullptr, 0);
        p -> setV(val);
        root = p;
        return p;
    }
    if (search(root, val) == 1) {
        Node *p = root;
        return p;
    }
    Node *prev = nullptr, *curr = root;
    while(curr != nullptr){
        if(val < curr -> getV()){
            prev = curr;
            curr = curr -> getL();
        }
        else{
            prev = curr;
            curr = curr -> getR();
        }
    }
    Node* son = new Node(prev, prev -> getH() + 1);
    son -> setV(val);
    son ->setParent(prev);
    if(val < prev -> getV()){
        prev -> setL(son);
    }
    else{
        prev -> setR(son);
    }
    Node* x = son -> getP();
    while(x != nullptr){
        x -> corrBalance();
        if(x -> getBal() == 0) return root;
        else if(x->getBal() == 1 || x->getBal() == -1) {
            x = x -> getP();
        }
        else{
            if(x->getBal() > 0){
                Node *succ = x -> getL();
                if(succ->getBal() > 0){
                    root = rightRot(succ, x, root);//right rotation succ around x
                    x -> corrBalance();
                    succ -> corrBalance();
                    return root;
                }
                else{
                    Node* succ2 = succ->getR();
                    root = leftRot(succ2, succ, root);//left rotation succ2 around succ
                    root = rightRot(succ2, x, root);//right rotation succ2 around x
                    x -> corrBalance();
                    succ -> corrBalance();
                    succ2 -> corrBalance();
                    return root;
                }
            }
            else{
                Node* succ = x -> getR();
                if(succ -> getBal() < 0){
                    root = leftRot(succ, x, root);//left rotation succ around x
                    succ -> corrBalance();
                    x -> corrBalance();
                    return root;
                }
                else{
                    Node *succ2 = succ -> getL();
                    root = rightRot(succ2, succ, root);//right rotation succ2 around succ
                    root = leftRot(succ2, x, root);//left rotation succ2 around x
                    x -> corrBalance();
                    succ -> corrBalance();
                    succ2 -> corrBalance();
                    return root;
                }
            }
        }
    }
    return root;
}

int search(Node* root, int key){
    Node *curr = root;
    while(1){
        if(curr == nullptr) return -1;
        else if(curr->getV() == key) return 1;
        else if(curr->getV() < key) curr = curr->getR();
        else curr = curr->getL();
    }
}

void deleteTree(Node* root){
    stack<Node*> s;
    s.push(root);
    while(!s.empty()){
        Node* x = s.top();
        s.pop();
        if(x->getL() != nullptr) s.push(x->getL());
        if(x->getR() != nullptr) s.push(x->getR());
        delete x;
    }
}

void printTree(Node* root){
    if(root == nullptr) {
        cout << "Prazan skup" << endl;
        return;
    }
    cout << root -> getV() << " ;" << endl << "-------------------------------------------" << endl;
    Node *buffer = nullptr;
    queue<Node*> q1;
    q1.push(root);
    q1.push(buffer);
    while(!q1.empty()){
        Node *x = q1.front();
        if(x == buffer){
            q1.pop();
            if(q1.empty()) break;
            else {
                q1.push(buffer);
                cout << endl << "-------------------------------------------" << endl;
            }
        }
        else{
            q1.pop();
            if(x->getL() == nullptr) cout << "null ";
            else{
                cout << x->getL()->getV() << " ";
                q1.push(x->getL());
            }
            if(x->getR() == nullptr) cout << "null ";
            else{
                cout << x->getR()->getV() << " ";
                q1.push(x->getR());
            }
            cout << ";";
        }
    }
    cout << endl;
}

Node* form(){
    Node* x = new Node(nullptr, 0);
    return x;
}

Node* intersect(Node* root1, Node* root2){
    if(root1 == nullptr || root2 == nullptr) return nullptr;
    Node* rootRes = nullptr;
    stack<Node*> s1;
    s1.push(root1);
    while(!s1.empty()){
        Node* x = s1.top();
        s1.pop();
        if(x->getR() != nullptr) s1.push(x->getR());
        if(x->getL() != nullptr) s1.push(x->getL());
        int key = x->getV();
        if(search(root2, key) == 1) rootRes = insert(rootRes, key);
    }
    return rootRes;
}


int main() {
    Node** arr = new Node*;
    int cnt = 0;
    while(1){
        cout << "----- MENI -----" << endl;
        cout << "Raspolozive opcije:" << endl;
        cout << "1. Formiranje praznog skupa" << endl;
        cout << "2. Umetanje novog elementa u skup" << endl;
        cout << "3. Provera pripadnosti elementa skupu" << endl;
        cout << "4. Ispis stabla koje predstavlja skup" << endl;
        cout << "5. Brisanje skupa iz memorije" << endl;
        cout << "6. Presek dva skupa" << endl;
        cout << "0. Terminacija programa" << endl;
        cout << "Vas izbor:";
        int x;
        cin >> x;
        while(x < 0 || x > 6){
            cout << endl << "Neadekvatan izbor, ponovo unesite redni broj zeljene akcije:";
            cin >> x;
        }
        if(x == 0) break;
        else if(x == 1){
            arr[cnt++] = nullptr;
        }
        else if(x == 2){
            cout << endl << "Izaberite koji skup birate, raspoloziv broj skupova: " << cnt;
            int n;
            cout << endl << "Vas izbor:";
            cin >> n;
            while(n > cnt){
                cout << endl << "Nepostojeci indeks, unesite postojeci indeks:";
                cin >> n;
            }
            while (1) {
                int key;
                cout << endl << "Unesite vrednost elementa koji unosite u skup";
                cin >> key;
                arr[n-1] = insert(arr[n - 1], key);
                int choice;
                cout << endl << "Element unet, da li zelite da unesete jos elemenata u izabrani skup?";
                cout << endl << "1. Da" << endl << "2. Ne";
                cout << endl << "Izbor:";
                cin >> choice;
                while (choice < 1 || choice > 2) {
                    cout << endl << "Izaberite adekvatnu opciju:";
                    cin >> choice;
                }
                if(choice == 2) break;
            }
        }
        else if (x == 3){
            cout << endl << "Izaberite koji skup birate, raspoloziv broj skupova: " << cnt;
            int n;
            cout << endl << "Vas izbor:";
            cin >> n;
            while(n > cnt){
                cout << endl << "Nepostojeci indeks, unesite postojeci indeks:";
                cin >> n;
            }
            while(1){
                int key;
                cout << endl << "Unesite kljuc pretrage:";
                cin >> key;
                if(search(arr[n-1], key) == 1) cout << endl << "Uspesna pretraga";
                else cout << endl << "Neuspesna pretraga";
                int choice;
                cout << endl << "Pretraga izvrsena, da li zelite opet da obavite pretragu nad istim skupom?";
                cout << endl << "1. Da" << endl << "2. Ne";
                cout << endl << "Izbor:";
                cin >> choice;
                while (choice < 1 || choice > 2) {
                    cout << endl << "Izaberite adekvatnu opciju:";
                    cin >> choice;
                }
                if(choice == 2) break;
            }
        }
        else if(x == 4){
            cout << endl << "Izaberite koji skup birate, raspoloziv broj skupova: " << cnt;
            int n;
            cout << endl << "Vas izbor:";
            cin >> n;
            while(n > cnt){
                cout << endl << "Nepostojeci indeks, unesite postojeci indeks:";
                cin >> n;
            }
            printTree(arr[n-1]);
        }
        else if (x == 5){
            cout << endl << "Izaberite koji skup birate, raspoloziv broj skupova: " << cnt;
            int n;
            cout << endl << "Vas izbor:";
            cin >> n;
            while(n > cnt){
                cout << endl << "Nepostojeci indeks, unesite postojeci indeks:";
                cin >> n;
            }
            Node *root = arr[n-1];
            for(int i = n-1; i < cnt - 1; i++){
                arr[i] = arr[i+1];
            }
            deleteTree(root);
            cnt--;
        }
        else if(x == 6){
            if(cnt < 2){
                cout << endl << "Morate da imate barem dva skupa za presek." << endl;
                continue;
            }
            cout << endl << "Unesite redne brojeve skupova";
            int n1, n2;
            cout << endl << "Skup broj 1:";
            cin >> n1;
            cout << endl << "Skup broj 2:";
            cin >> n2;
            if(n1 > cnt || n2 > cnt){
                cout << endl << "Jedan od indeksa je neadekvatan, prekid operacije" << endl;
                continue;
            }
            Node* root = intersect(arr[n1 - 1], arr[n2 - 1]);
            printTree(root);
            cout << endl << "Ispis preseka skupova";
            cout << endl << "Da li zelite da sacuvate ovaj skup kao zaseban skup?";
            cout << endl << "1. Da" << endl << "2. Ne";
            cout << endl << "Vas izbor:";
            int choice;
            cin >> choice;
            while(choice < 1 || choice > 2){
                cout << endl << "Unesite adekvatnu opciju:";
                cin >> choice;
            }
            if(choice == 1){
                arr[cnt++] = root;
            }
        }
    }
    delete[] arr;
    return 0;
}