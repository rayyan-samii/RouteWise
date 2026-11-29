#pragma once
#define _CRT_SECURE_NO_WARNINGS
#define _HAS_STD_BYTE 0

#include <iostream>
#include <cstring>
#include <string>
using namespace std;

const int naml = 50;
const int phl = 20;
const int addl = 80;
const int linel = 256;
const int maxloc = 50;
const int maxkm = 100000;
const int maxid = 999999999;
const int inf = 1000000000;
const int maxkey = 5000;

const int reg = 0;
const int waitn = 1;
const int waitu = 2;
const int ofd = 3;
const int deliv = 4;

struct cust {
    int id;
    char name[naml];
    char phone[phl];
    char address[addl];
    cust* next;
};

struct parc {
    int tid;
    int custid;
    int source;
    int destination;
    double weight;
    int priority;
    int status;
    int arrno;
    parc* next;
};

struct act {
    parc* parcel;
    int oldst;
};

template <class t>
class stk {
private:
    struct nod {
        t data;
        nod* next;
    };
    nod* topn;
    int count;

public:
    stk() {
        topn = NULL;
        count = 0;
    }

    ~stk() {
        while (topn != NULL) {
            nod* temp = topn;
            topn = topn->next;
            delete temp;
        }
    }

    void push(t value) {
        nod* n = new nod;
        n->data = value;
        n->next = topn;
        topn = n;
        count++;
    }

    bool pop(t& value) {
        if (topn == NULL)
            return false;
        nod* temp = topn;
        value = temp->data;
        topn = temp->next;
        delete temp;
        count--;
        return true;
    }

    bool isempty() const { return topn == NULL; }
    int size() const { return count; }
};

template <class t>
class que {
public:
    struct nod {
        t data;
        nod* next;
    };

private:
    nod* front;
    nod* rear;
    int count;

public:
    que() {
        front = NULL;
        rear = NULL;
        count = 0;
    }

    ~que() {
        while (front != NULL) {
            nod* temp = front;
            front = front->next;
            delete temp;
        }
    }

    void enqueue(t value) {
        nod* n = new nod;
        n->data = value;
        n->next = NULL;
        if (rear == NULL) {
            front = n;
            rear = n;
        }
        else {
            rear->next = n;
            rear = n;
        }
        count++;
    }

    void pushf(t value) {
        nod* n = new nod;
        n->data = value;
        n->next = front;
        front = n;
        if (rear == NULL)
            rear = n;
        count++;
    }

    bool dequeue(t& value) {
        if (front == NULL)
            return false;
        nod* temp = front;
        value = temp->data;
        front = front->next;
        if (front == NULL)
            rear = NULL;
        delete temp;
        count--;
        return true;
    }

    bool remove(t value) {
        nod* prev = NULL;
        nod* cur = front;
        while (cur != NULL && cur->data != value) {
            prev = cur;
            cur = cur->next;
        }
        if (cur == NULL)
            return false;
        if (prev == NULL)
            front = cur->next;
        else
            prev->next = cur->next;
        if (cur == rear)
            rear = prev;
        delete cur;
        count--;
        return true;
    }

    bool isempty() const { return front == NULL; }
    int size() const { return count; }
    const nod* head() const { return front; }
};

class clist {
private:
    cust* head;
    cust* tail;
    int count;

public:
    clist();
    ~clist();
    void add(cust* c);
    cust* find(int id) const;
    cust* gethead() const;
    int size() const;
};

class plist {
private:
    parc* head;
    parc* tail;
    int count;

public:
    plist();
    ~plist();
    void add(parc* p);
    parc* gethead() const;
    int countst(int status) const;
    int size() const;
};

class hlist {
private:
    struct nod {
        int tid;
        int status;
        nod* prev;
        nod* next;
    };
    nod* head;
    nod* tail;
    int count;

public:
    hlist();
    ~hlist();
    void add(int tid, int status);
    void poplast();
    void display() const;
    int size() const;
};

class htab {
private:
    parc** table;
    int capacity;
    int used;
    void place(parc* p);
    void grow();

public:
    htab();
    ~htab();
    void insert(parc* p);
    parc* search(int tid, int& probes) const;
    int getcap() const;
    int getused() const;
};

class pheap {
private:
    parc** items;
    int capacity;
    int count;
    bool higher(parc* a, parc* b) const;
    void swapit(int i, int j);
    void up(int i);
    void down(int i);

public:
    pheap();
    ~pheap();
    void insert(parc* p);
    parc* poptop();
    bool remove(parc* p);
    int copyord(parc** out) const;
    bool isempty() const;
    int size() const;
};

struct tnode {
    int key;
    parc* parcel;
    tnode* left;
    tnode* right;
    int height;
};

class btree {
protected:
    tnode* root;
    tnode* mknode(int key, parc* p);

private:
    void destroy(tnode* node);
    int geth(tnode* node) const;
    void walk(tnode* node, int order, parc** out, int& n) const;
    void draw(tnode* node, int depth) const;

public:
    btree();
    virtual ~btree();
    virtual bool insert(int key, parc* p);
    parc* search(int key, int& comparisons) const;
    int height() const;
    void traverse(int order, parc** out, int& n) const;
    void shape() const;
};

class atree : public btree {
private:
    int rotations;
    int nodeh(tnode* node) const;
    void updh(tnode* node);
    tnode* rotl(tnode* node);
    tnode* rotr(tnode* node);
    tnode* insnode(tnode* node, int key, parc* p, bool& added);

public:
    atree();
    bool insert(int key, parc* p);
    int getrot() const;
};

struct edge {
    int to;
    int distance;
    edge* next;
};

class graph {
private:
    string names[maxloc];
    edge* adj[maxloc];
    int matrix[maxloc][maxloc];
    int vertices;
    int roads;
    void setedge(int from, int to, int distance);

public:
    graph();
    ~graph();
    int addloc(const string& name);
    int findloc(const string& name) const;
    bool addrd(int a, int b, int distance);
    string getname(int index) const;
    int loccnt() const;
    int rdcnt() const;
    void showloc() const;
    void showadj() const;
    void showmat() const;
    void bfs(int start, int target) const;
    void dfs(int start, int target) const;
    void shortest(int source, int destination) const;
    void mst() const;
};

class dsys {
private:
    clist customers;
    plist parcels;
    htab ht;
    btree bst;
    atree avl;
    que<parc*> nque;
    pheap uheap;
    stk<act> ustk;
    hlist history;
    graph city;
    int nextarr;

    bool addcus(int id, const char* name, const char* phone, const char* address);
    bool addpar(int tid, int custid, int source, int destination,
        double weight, int priority);
    parc* askpar();
    int pickloc(const char* prompt) const;
    void showpar(const parc* p) const;
    void setst(parc* p, int newst);

public:
    dsys();
    void regcus();
    void regpar();
    void findpar();
    void addreq(bool urgent);
    void process();
    void deliver();
    void undo();
    void showpend() const;
    void showrec() const;
    void citynet();
    void travnet(bool usebfs) const;
    void route() const;
    void minnet() const;
    void cmptree() const;
    void stats() const;
};

const char* stname(int status);
int readint(const char* prompt, int low, int high);
double readdbl(const char* prompt, double low, double high);
void readstr(const char* prompt, char* out, int size);
void readstr(const char* prompt, string& out);