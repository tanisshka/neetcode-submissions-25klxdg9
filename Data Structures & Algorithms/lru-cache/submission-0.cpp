struct Node{
    Node* prev;
    int key;
    int value;
    Node* next;

    Node(int key,int value){
        this->key=key;
        this->value=value;
        prev=next=nullptr;
    }
};

class LRUCache {
private:
    Node* head;
    Node* tail;

    unordered_map<int,Node*> m;
    int limit;

    void addNode(Node* newNode){
        newNode->prev=head;
        newNode->next=head->next;
        head->next->prev=newNode;
        head->next=newNode;
    }

    void delNode(Node* node){
        node->prev->next=node->next;
        node->next->prev=node->prev;
    }

public:
    LRUCache(int capacity) {
        limit=capacity;
        head=new Node(-1,-1);
        tail=new Node(-1,-1);

        head->next=tail;
        tail->prev=head;
    }

    
    int get(int key) {
        if(m.find(key)==m.end()){
            return -1;
        }
        int value=m[key]->value;
        Node* p=m[key];
        m.erase(p->key);
        delNode(p);
        Node* newNode=new Node(key,value);
        addNode(newNode);
        m[key]=newNode;

        return value;
    }
    
    void put(int key, int value) {
        if(m.find(key)!=m.end()){
            Node* p=m[key];
            m.erase(key);
            delNode(p);
        }

        if(m.size()==limit){
            m.erase(tail->prev->key);
            delNode(tail->prev);
        }

        Node* newNode=new Node(key,value);
        addNode(newNode);
        m[key]=newNode;
    }
};

