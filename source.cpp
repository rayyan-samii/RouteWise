#include "head.h"

const char* stname(int status) {
    
    if (status == reg) return "Registered";
    if (status == waitn) return "Waiting (Normal)";
    if (status == waitu) return "Waiting (Urgent)";
    if (status == ofd) return "Out for Delivery";
    return "Delivered";
}

static void trim(char* text) {
    int length = strlen(text);
    while (length > 0 && (text[length - 1] == ' ' || text[length - 1] == '\t' ||
        text[length - 1] == '\r')) {
        length--;
        text[length] = '\0';
    }
    int start = 0;
    while (text[start] == ' ' || text[start] == '\t')
        start++;
    if (start > 0) {
        int i = 0;
        while (text[start + i] != '\0') {
            text[i] = text[start + i];
            i++;
        }
        text[i] = '\0';
    }
}

static bool readln(char* buffer, int size) {
    cin.getline(buffer, size);
    if (cin.fail() && !cin.eof()) {
        cin.clear();
        cin.ignore(10000, '\n');
    }
    trim(buffer);
    return !(cin.eof() && buffer[0] == '\0');
}

static bool toint(const char* text, int& value) {
    int length = strlen(text);
    if (length == 0 || length > 9)
        return false;
    value = 0;
    for (int i = 0; i < length; i++) {
        if (text[i] < '0' || text[i] > '9')
            return false;
        value = value * 10 + (text[i] - '0');
    }
    return true;
}

static bool todbl(const char* text, double& value) {
    int digits = 0;
    bool dot = false;
    double place = 0.1;
    value = 0;
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] == '.' && !dot) {
            dot = true;
        }
        else if (text[i] >= '0' && text[i] <= '9') {
            if (dot) {
                value += (text[i] - '0') * place;
                place /= 10;
            }
            else {
                value = value * 10 + (text[i] - '0');
            }
            digits++;
        }
        else {
            return false;
        }
    }
    return digits > 0;
}

int readint(const char* prompt, int low, int high) {
    char line[linel];
    int value;
    while (true) {
        cout << prompt;
        if (!readln(line, linel))
            return low;
        if (toint(line, value) && value >= low && value <= high)
            return value;
        
        cout << "Invalid input. Enter a number from " << low << " to " << high << ".\n";
    }
}

double readdbl(const char* prompt, double low, double high) {
    char line[linel];
    double value;
    while (true) {
        cout << prompt;
        if (!readln(line, linel))
            return low;
        if (todbl(line, value) && value >= low && value <= high)
            return value;
        cout << "Invalid input. Enter a value from " << low << " to " << high << ".\n";
    }
}

void readstr(const char* prompt, char* out, int size) {
    char line[linel];
    while (true) {
        cout << prompt;
        if (!readln(line, linel)) {
            strcpy(out, "Unknown");
            return;
        }
        if (line[0] != '\0' && (int)strlen(line) < size) {
            strcpy(out, line);
            return;
        }
        cout << "Enter between 1 and " << size - 1 << " characters.\n";
    }
}

void readstr(const char* prompt, string& out) {
    while (true) {
        cout << prompt;
        if (!getline(cin, out)) {
            out = "Unknown";
            return;
        }
        size_t start = out.find_first_not_of(" \t\r");
        if (start != string::npos) {
            size_t end = out.find_last_not_of(" \t\r");
            out = out.substr(start, end - start + 1);
            return;
        }
        cout << "The name cannot be empty.\n";
    }
}

clist::clist() {
    head = NULL;
    tail = NULL;
    count = 0;
}

clist::~clist() {
    while (head != NULL) {
        cust* temp = head;
        head = head->next;
        delete temp;
    }
}

void clist::add(cust* c) {
    c->next = NULL;
    if (head == NULL) {
        head = c;
        tail = c;
    }
    else {
        tail->next = c;
        tail = c;
    }
    count++;
}

cust* clist::find(int id) const {
    cust* cur = head;
    while (cur != NULL && cur->id != id)
        cur = cur->next;
    return cur;
}

cust* clist::gethead() const { return head; }
int clist::size() const { return count; }

plist::plist() {
    head = NULL;
    tail = NULL;
    count = 0;
}

plist::~plist() {
    while (head != NULL) {
        parc* temp = head;
        head = head->next;
        delete temp;
    }
}

void plist::add(parc* p) {
    p->next = NULL;
    if (head == NULL) {
        head = p;
        tail = p;
    }
    else {
        tail->next = p;
        tail = p;
    }
    count++;
}

parc* plist::gethead() const { return head; }
int plist::size() const { return count; }

int plist::countst(int status) const {
    int total = 0;
    for (parc* cur = head; cur != NULL; cur = cur->next) {
        if (cur->status == status)
            total++;
    }
    return total;
}

hlist::hlist() {
    head = NULL;
    tail = NULL;
    count = 0;
}

hlist::~hlist() {
    while (head != NULL)
        poplast();
}

void hlist::add(int tid, int status) {
    nod* n = new nod;
    n->tid = tid;
    n->status = status;
    n->next = NULL;
    n->prev = tail;
    if (tail == NULL)
        head = n;
    else
        tail->next = n;
    tail = n;
    count++;
}

void hlist::poplast() {
    if (tail == NULL)
        return;
    nod* temp = tail;
    tail = tail->prev;
    if (tail == NULL)
        head = NULL;
    else
        tail->next = NULL;
    delete temp;
    count--;
}

void hlist::display() const {
    if (head == NULL) {
        cout << "No delivery history yet.\n";
        return;
    }
    int number = 1;
    for (nod* cur = head; cur != NULL; cur = cur->next) {
        cout << number << ". Parcel " << cur->tid << " -> "
            << stname(cur->status) << "\n";
        number++;
    }
}

int hlist::size() const { return count; }

static bool isprime(int n) {
    if (n < 2)
        return false;
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0)
            return false;
    }
    return true;
}

htab::htab() {
    capacity = 11;
    used = 0;
    table = new parc * [capacity];
    for (int i = 0; i < capacity; i++)
        table[i] = NULL;
}

htab::~htab() {
    delete[] table;
}

void htab::place(parc* p) {
    int index = p->tid % capacity;
    while (table[index] != NULL)
        index = (index + 1) % capacity;
    table[index] = p;
}

void htab::grow() {
    parc** oldtab = table;
    int oldcap = capacity;

    capacity = capacity * 2 + 1;
    while (!isprime(capacity))
        capacity++;

    table = new parc * [capacity];
    for (int i = 0; i < capacity; i++)
        table[i] = NULL;
    for (int i = 0; i < oldcap; i++) {
        if (oldtab[i] != NULL)
            place(oldtab[i]);
    }
    delete[] oldtab;
}

void htab::insert(parc* p) {
    if ((used + 1) * 10 > capacity * 7)
        grow();
    place(p);
    used++;
}

parc* htab::search(int tid, int& probes) const {
    int index = tid % capacity;
    probes = 0;
    while (probes < capacity) {
        probes++;
        if (table[index] == NULL)
            return NULL;
        if (table[index]->tid == tid)
            return table[index];
        index = (index + 1) % capacity;
    }
    return NULL;
}

int htab::getcap() const { return capacity; }
int htab::getused() const { return used; }

pheap::pheap() {
    capacity = 10;
    count = 0;
    items = new parc * [capacity];
}

pheap::~pheap() {
    delete[] items;
}

bool pheap::higher(parc* a, parc* b) const {
    if (a->priority != b->priority)
        return a->priority > b->priority;
    return a->arrno < b->arrno;
}

void pheap::swapit(int i, int j) {
    parc* temp = items[i];
    items[i] = items[j];
    items[j] = temp;
}

void pheap::up(int i) {
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (!higher(items[i], items[parent]))
            break;
        swapit(i, parent);
        i = parent;
    }
}

void pheap::down(int i) {
    while (true) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int best = i;
        if (left < count && higher(items[left], items[best]))
            best = left;
        if (right < count && higher(items[right], items[best]))
            best = right;
        if (best == i)
            break;
        swapit(i, best);
        i = best;
    }
}

void pheap::insert(parc* p) {
    if (count == capacity) {
        parc** bigger = new parc * [capacity * 2];
        for (int i = 0; i < count; i++)
            bigger[i] = items[i];
        delete[] items;
        items = bigger;
        capacity *= 2;
    }
    items[count] = p;
    count++;
    up(count - 1);
}

parc* pheap::poptop() {
    if (count == 0)
        return NULL;
    parc* top = items[0];
    count--;
    if (count > 0) {
        items[0] = items[count];
        down(0);
    }
    return top;
}

bool pheap::remove(parc* p) {
    for (int i = 0; i < count; i++) {
        if (items[i] == p) {
            count--;
            if (i < count) {
                items[i] = items[count];
                up(i);
                down(i);
            }
            return true;
        }
    }
    return false;
}

int pheap::copyord(parc** out) const {
    pheap temp;
    for (int i = 0; i < count; i++)
        temp.insert(items[i]);
    int n = 0;
    while (!temp.isempty()) {
        out[n] = temp.poptop();
        n++;
    }
    return n;
}

bool pheap::isempty() const { return count == 0; }
int pheap::size() const { return count; }

btree::btree() {
    root = NULL;
}

btree::~btree() {
    destroy(root);
}

void btree::destroy(tnode* node) {
    if (node == NULL)
        return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

tnode* btree::mknode(int key, parc* p) {
    tnode* n = new tnode;
    n->key = key;
    n->parcel = p;
    n->left = NULL;
    n->right = NULL;
    n->height = 1;
    return n;
}

bool btree::insert(int key, parc* p) {
    if (root == NULL) {
        root = mknode(key, p);
        return true;
    }
    tnode* cur = root;
    while (true) {
        if (key == cur->key)
            return false;
        if (key < cur->key) {
            if (cur->left == NULL) {
                cur->left = mknode(key, p);
                return true;
            }
            cur = cur->left;
        }
        else {
            if (cur->right == NULL) {
                cur->right = mknode(key, p);
                return true;
            }
            cur = cur->right;
        }
    }
}

parc* btree::search(int key, int& comparisons) const {
    tnode* cur = root;
    comparisons = 0;
    while (cur != NULL) {
        comparisons++;
        if (key == cur->key)
            return cur->parcel;
        if (key < cur->key)
            cur = cur->left;
        else
            cur = cur->right;
    }
    return NULL;
}

int btree::geth(tnode* node) const {
    if (node == NULL)
        return 0;
    int left = geth(node->left);
    int right = geth(node->right);
    return 1 + (left > right ? left : right);
}

int btree::height() const {
    return geth(root);
}

void btree::walk(tnode* node, int order, parc** out, int& n) const {
    if (node == NULL)
        return;
    if (order == 2)
        out[n++] = node->parcel;
    walk(node->left, order, out, n);
    if (order == 1)
        out[n++] = node->parcel;
    walk(node->right, order, out, n);
    if (order == 3)
        out[n++] = node->parcel;
}

void btree::traverse(int order, parc** out, int& n) const {
    n = 0;
    walk(root, order, out, n);
}

void btree::draw(tnode* node, int depth) const {
    if (node == NULL)
        return;
    draw(node->right, depth + 1);
    for (int i = 0; i < depth; i++)
        cout << "      ";
    cout << node->key << "\n";
    draw(node->left, depth + 1);
}

void btree::shape() const {
    if (root == NULL)
        cout << "(empty tree)\n";
    else
        draw(root, 0);
}

atree::atree() {
    rotations = 0;
}

int atree::nodeh(tnode* node) const {
    return node == NULL ? 0 : node->height;
}

void atree::updh(tnode* node) {
    int left = nodeh(node->left);
    int right = nodeh(node->right);
    node->height = 1 + (left > right ? left : right);
}

tnode* atree::rotl(tnode* node) {
    tnode* nroot = node->right;
    node->right = nroot->left;
    nroot->left = node;
    updh(node);
    updh(nroot);
    rotations++;
    return nroot;
}

tnode* atree::rotr(tnode* node) {
    tnode* nroot = node->left;
    node->left = nroot->right;
    nroot->right = node;
    updh(node);
    updh(nroot);
    rotations++;
    return nroot;
}

tnode* atree::insnode(tnode* node, int key, parc* p, bool& added) {
    if (node == NULL) {
        added = true;
        return mknode(key, p);
    }
    if (key < node->key)
        node->left = insnode(node->left, key, p, added);
    else if (key > node->key)
        node->right = insnode(node->right, key, p, added);
    else
        return node;

    updh(node);
    int balance = nodeh(node->left) - nodeh(node->right);

    if (balance > 1) {
        if (key > node->left->key)
            node->left = rotl(node->left);
        return rotr(node);
    }
    if (balance < -1) {
        if (key < node->right->key)
            node->right = rotr(node->right);
        return rotl(node);
    }
    return node;
}

bool atree::insert(int key, parc* p) {
    bool added = false;
    root = insnode(root, key, p, added);
    return added;
}

int atree::getrot() const { return rotations; }

graph::graph() {
    vertices = 0;
    roads = 0;
    for (int i = 0; i < maxloc; i++) {
        adj[i] = NULL;
        for (int j = 0; j < maxloc; j++)
            matrix[i][j] = 0;
    }
}

graph::~graph() {
    for (int i = 0; i < vertices; i++) {
        while (adj[i] != NULL) {
            edge* temp = adj[i];
            adj[i] = temp->next;
            delete temp;
        }
    }
}

int graph::findloc(const string& name) const {
    for (int i = 0; i < vertices; i++) {
        if (names[i] == name)
            return i;
    }
    return -1;
}

int graph::addloc(const string& name) {
    if (vertices == maxloc || name.empty() || findloc(name) != -1)
        return -1;
    names[vertices] = name;
    vertices++;
    return vertices - 1;
}

void graph::setedge(int from, int to, int distance) {
    matrix[from][to] = distance;

    edge* prev = NULL;
    edge* cur = adj[from];
    while (cur != NULL) {
        if (cur->to == to) {
            cur->distance = distance;
            return;
        }
        prev = cur;
        cur = cur->next;
    }
    edge* n = new edge;
    n->to = to;
    n->distance = distance;
    n->next = NULL;
    if (prev == NULL)
        adj[from] = n;
    else
        prev->next = n;
}

bool graph::addrd(int a, int b, int distance) {
    if (a < 0 || b < 0 || a >= vertices || b >= vertices || a == b ||
        distance <= 0 || distance > maxkm)
        return false;
    if (matrix[a][b] == 0)
        roads++;
    setedge(a, b, distance);
    setedge(b, a, distance);
    return true;
}

string graph::getname(int index) const { return names[index]; }
int graph::loccnt() const { return vertices; }
int graph::rdcnt() const { return roads; }

void graph::showloc() const {
    for (int i = 0; i < vertices; i++)
        cout << "  " << i + 1 << ". " << names[i] << "\n";
}

void graph::showadj() const {
    cout << "\n--- Adjacency List ---\n";
    for (int i = 0; i < vertices; i++) {
        cout << names[i] << " :";
        for (edge* e = adj[i]; e != NULL; e = e->next)
            cout << " [" << names[e->to] << ", " << e->distance << " km]";
        cout << "\n";
    }
}

void graph::showmat() const {
    cout << "\n--- Adjacency Matrix (km, 0 = no direct road) ---\n";
    showloc();
    cout.width(5);
    cout << " ";
    for (int j = 0; j < vertices; j++) {
        cout.width(7);
        cout << j + 1;
    }
    cout << "\n";
    for (int i = 0; i < vertices; i++) {
        cout.width(5);
        cout << i + 1;
        for (int j = 0; j < vertices; j++) {
            cout.width(7);
            cout << matrix[i][j];
        }
        cout << "\n";
    }
}

void graph::bfs(int start, int target) const {
    bool visited[maxloc] = { false };
    que<int> q;
    q.enqueue(start);
    visited[start] = true;

    cout << "BFS order: ";
    bool first = true;
    int current;
    while (q.dequeue(current)) {
        if (!first)
            cout << " -> ";
        cout << names[current];
        first = false;
        for (edge* e = adj[current]; e != NULL; e = e->next) {
            if (!visited[e->to]) {
                visited[e->to] = true;
                q.enqueue(e->to);
            }
        }
    }
    cout << "\n";
    if (target != -1)
        cout << names[target] << (visited[target] ? " is " : " is NOT ")
        << "reachable from " << names[start] << ".\n";
}

void graph::dfs(int start, int target) const {
    bool visited[maxloc] = { false };
    stk<int> s;
    s.push(start);

    cout << "DFS order: ";
    bool first = true;
    int current;
    while (s.pop(current)) {
        if (visited[current])
            continue;
        visited[current] = true;
        if (!first)
            cout << " -> ";
        cout << names[current];
        first = false;

        int next[maxloc];
        int n = 0;
        for (edge* e = adj[current]; e != NULL; e = e->next) {
            if (!visited[e->to])
                next[n++] = e->to;
        }
        for (int i = n - 1; i >= 0; i--)
            s.push(next[i]);
    }
    cout << "\n";
    if (target != -1)
        cout << names[target] << (visited[target] ? " is " : " is NOT ")
        << "reachable from " << names[start] << ".\n";
}

void graph::shortest(int source, int destination) const {
    int dist[maxloc];
    int parent[maxloc];
    bool done[maxloc];
    for (int i = 0; i < vertices; i++) {
        dist[i] = inf;
        parent[i] = -1;
        done[i] = false;
    }
    dist[source] = 0;

    for (int step = 0; step < vertices; step++) {
        int u = -1;
        for (int i = 0; i < vertices; i++) {
            if (!done[i] && dist[i] < inf && (u == -1 || dist[i] < dist[u]))
                u = i;
        }
        if (u == -1)
            break;
        done[u] = true;
        for (edge* e = adj[u]; e != NULL; e = e->next) {
            if (!done[e->to] && dist[u] + e->distance < dist[e->to]) {
                dist[e->to] = dist[u] + e->distance;
                parent[e->to] = u;
            }
        }
    }

    cout << "\nSource: " << names[source] << "\n";
    cout << "Destination: " << names[destination] << "\n";
    if (dist[destination] == inf) {
        cout << "No route exists between these locations.\n";
        return;
    }

    stk<int> path;
    for (int v = destination; v != -1; v = parent[v])
        path.push(v);

    cout << "Recommended Route:\n";
    int v;
    while (path.pop(v)) {
        cout << names[v];
        if (!path.isempty())
            cout << " -> ";
    }
    cout << "\nTotal Distance: " << dist[destination] << " km\n";
}

void graph::mst() const {
    if (vertices == 0) {
        cout << "The network has no locations.\n";
        return;
    }
    bool intree[maxloc];
    int best[maxloc];
    int from[maxloc];
    for (int i = 0; i < vertices; i++) {
        intree[i] = false;
        best[i] = inf;
        from[i] = -1;
    }
    best[0] = 0;
    int total = 0;
    int joined = 0;

    cout << "\n--- Minimum Spanning Tree ---\n";
    for (int step = 0; step < vertices; step++) {
        int u = -1;
        for (int i = 0; i < vertices; i++) {
            if (!intree[i] && best[i] < inf && (u == -1 || best[i] < best[u]))
                u = i;
        }
        if (u == -1)
            break;
        intree[u] = true;
        joined++;
        if (from[u] != -1) {
            cout << names[from[u]] << " - " << names[u] << " : " << best[u] << " km\n";
            total += best[u];
        }
        for (int v = 0; v < vertices; v++) {
            if (!intree[v] && matrix[u][v] != 0 && matrix[u][v] < best[v]) {
                best[v] = matrix[u][v];
                from[v] = u;
            }
        }
    }

    if (joined < vertices) {
        cout << "The network is not connected, so no spanning tree can link all locations.\n";
        cout << "Not connected to " << names[0] << ":\n";
        for (int i = 0; i < vertices; i++) {
            if (!intree[i])
                cout << "  " << names[i] << "\n";
        }
        cout << "Cost of the connected part: " << total << " km\n";
    }
    else {
        cout << "Total Network Cost: " << total << " km\n";
    }
}

dsys::dsys() {
    nextarr = 1;
}

bool dsys::addcus(int id, const char* name, const char* phone,
    const char* address) {
    if (id <= 0 || customers.find(id) != NULL || strlen(name) >= (size_t)naml ||
        strlen(phone) >= (size_t)phl || strlen(address) >= (size_t)addl)
        return false;
    cust* c = new cust;
    c->id = id;
    strcpy(c->name, name);
    strcpy(c->phone, phone);
    strcpy(c->address, address);
    customers.add(c);
    return true;
}

bool dsys::addpar(int tid, int custid, int source,
    int destination, double weight, int priority) {
    int probes;
    if (tid <= 0 || ht.search(tid, probes) != NULL ||
        customers.find(custid) == NULL || source < 0 || destination < 0 ||
        source == destination || weight <= 0 || priority < 1 || priority > 5)
        return false;

    parc* p = new parc;
    p->tid = tid;
    p->custid = custid;
    p->source = source;
    p->destination = destination;
    p->weight = weight;
    p->priority = priority;
    p->status = reg;
    p->arrno = 0;

    parcels.add(p);
    ht.insert(p);
    bst.insert(tid, p);
    avl.insert(tid, p);
    return true;
}

int dsys::pickloc(const char* prompt) const {
    if (city.loccnt() == 0) {
        cout << "No locations yet. Add them from option 11.\n";
        return -1;
    }
    city.showloc();
    return readint(prompt, 1, city.loccnt()) - 1;
}

void dsys::showpar(const parc* p) const {
    cust* c = customers.find(p->custid);
    cout << "ID " << p->tid << " | " << c->name << " | "
        << city.getname(p->source) << " -> " << city.getname(p->destination)
        << " | " << p->weight << " kg | Priority " << p->priority
        << " | " << stname(p->status) << "\n";
}

parc* dsys::askpar() {
    int id = readint("Tracking ID: ", 1, maxid);
    int probes;
    parc* p = ht.search(id, probes);
    if (p == NULL)
        cout << "Parcel not found.\n";
    return p;
}

void dsys::setst(parc* p, int newst) {
    act a;
    a.parcel = p;
    a.oldst = p->status;
    ustk.push(a);
    p->status = newst;
}

void dsys::regcus() {
    int id = readint("Customer ID: ", 1, maxid);
    if (customers.find(id) != NULL) {
        cout << "A customer with this ID already exists.\n";
        return;
    }
    char name[naml], phone[phl], address[addl];
    readstr("Name: ", name, naml);
    readstr("Phone: ", phone, phl);
    readstr("Address: ", address, addl);
    addcus(id, name, phone, address);
    cout << "Customer registered.\n";
}

void dsys::regpar() {
    if (customers.size() == 0) {
        cout << "Register a customer first.\n";
        return;
    }
    if (city.loccnt() < 2) {
        cout << "At least two locations are needed (option 11).\n";
        return;
    }
    int tid = readint("Tracking ID: ", 1, maxid);
    int probes;
    if (ht.search(tid, probes) != NULL) {
        cout << "This tracking ID already exists.\n";
        return;
    }
    int cid = readint("Customer ID: ", 1, maxid);
    if (customers.find(cid) == NULL) {
        cout << "Customer not found.\n";
        return;
    }
    int source = pickloc("Source number: ");
    int destination = pickloc("Destination number: ");
    if (source == destination) {
        cout << "Source and destination must be different.\n";
        return;
    }
    double weight = readdbl("Weight (kg): ", 0.01, 10000);
    int priority = readint("Priority (1 = lowest, 5 = highest): ", 1, 5);
    if (addpar(tid, cid, source, destination, weight, priority))
        cout << "Parcel registered.\n";
}

void dsys::findpar() {
    int id = readint("Tracking ID: ", 1, maxid);
    int probes, bstst, avlst;
    parc* p = ht.search(id, probes);
    bst.search(id, bstst);
    avl.search(id, avlst);

    if (p == NULL)
        cout << "Parcel not found.\n";
    else
        showpar(p);
    cout << "Hash table probes: " << probes << "\n";
    cout << "BST comparisons  : " << bstst << "\n";
    cout << "AVL comparisons  : " << avlst << "\n";
}

void dsys::addreq(bool urgent) {
    parc* p = askpar();
    if (p == NULL)
        return;
    if (p->status != reg) {
        cout << "Request not allowed. Current status: " << stname(p->status) << "\n";
        return;
    }
    p->arrno = nextarr++;
    if (urgent) {
        setst(p, waitu);
        uheap.insert(p);
        cout << "Urgent request added with priority " << p->priority << ".\n";
    }
    else {
        setst(p, waitn);
        nque.enqueue(p);
        cout << "Normal request added to the queue.\n";
    }
}

void dsys::process() {
    parc* p = NULL;
    if (!uheap.isempty())
        p = uheap.poptop();
    else if (!nque.dequeue(p)) {
        cout << "No pending delivery requests.\n";
        return;
    }
    setst(p, ofd);
    history.add(p->tid, ofd);
    cout << "Dispatched:\n";
    showpar(p);
    city.shortest(p->source, p->destination);
}

void dsys::deliver() {
    parc* p = askpar();
    if (p == NULL)
        return;
    if (p->status != ofd) {
        cout << "Only a parcel that is out for delivery can be marked delivered.\n";
        cout << "Current status: " << stname(p->status) << "\n";
        return;
    }
    setst(p, deliv);
    history.add(p->tid, deliv);
    cout << "Parcel " << p->tid << " marked as delivered.\n";
}

void dsys::undo() {
    act a;
    if (!ustk.pop(a)) {
        cout << "Nothing to undo.\n";
        return;
    }
    parc* p = a.parcel;
    int current = p->status;

    if (a.oldst == reg) {
        if (current == waitn)
            nque.remove(p);
        else
            uheap.remove(p);
    }
    else if (a.oldst == waitn) {
        nque.pushf(p);
        history.poplast();
    }
    else if (a.oldst == waitu) {
        uheap.insert(p);
        history.poplast();
    }
    else {
        history.poplast();
    }
    p->status = a.oldst;
    cout << "Undone: parcel " << p->tid << " changed from "
        << stname(current) << " back to " << stname(p->status) << ".\n";
}

void dsys::showpend() const {
    cout << "\n--- Urgent Requests (dispatch order) ---\n";
    if (uheap.isempty()) {
        cout << "None\n";
    }
    else {
        parc** list = new parc * [uheap.size()];
        int n = uheap.copyord(list);
        for (int i = 0; i < n; i++)
            showpar(list[i]);
        delete[] list;
    }

    cout << "\n--- Normal Requests (arrival order) ---\n";
    if (nque.isempty())
        cout << "None\n";
    for (const que<parc*>::nod* q = nque.head(); q != NULL; q = q->next)
        showpar(q->data);

    cout << "\n--- Out for Delivery ---\n";
    if (parcels.countst(ofd) == 0)
        cout << "None\n";
    for (parc* p = parcels.gethead(); p != NULL; p = p->next) {
        if (p->status == ofd)
            showpar(p);
    }
}

void dsys::showrec() const {
    cout << "1. Parcels (BST inorder, sorted by ID)\n";
    cout << "2. Parcels (BST preorder)\n";
    cout << "3. Parcels (BST postorder)\n";
    cout << "4. Customers\n";
    cout << "5. Delivery history\n";
    int choice = readint("Choice: ", 1, 5);

    if (choice == 4) {
        if (customers.size() == 0)
            cout << "No customers.\n";
        for (cust* c = customers.gethead(); c != NULL; c = c->next)
            cout << "ID " << c->id << " | " << c->name << " | " << c->phone
            << " | " << c->address << "\n";
    }
    else if (choice == 5) {
        history.display();
    }
    else {
        if (parcels.size() == 0) {
            cout << "No parcels.\n";
            return;
        }
        parc** list = new parc * [parcels.size()];
        int n;
        bst.traverse(choice, list, n);
        for (int i = 0; i < n; i++)
            showpar(list[i]);
        delete[] list;
    }
}

void dsys::citynet() {
    cout << "1. Display network (list and matrix)\n";
    cout << "2. Add location\n";
    cout << "3. Add or update road\n";
    int choice = readint("Choice: ", 1, 3);

    if (choice == 1) {
        if (city.loccnt() == 0) {
            cout << "The network is empty.\n";
            return;
        }
        city.showadj();
        city.showmat();
    }
    else if (choice == 2) {
        string name;
        readstr("Location name: ", name);
        if (city.addloc(name) == -1)
            cout << "Could not add: duplicate name or network is full.\n";
        else
            cout << "Location added.\n";
    }
    else {
        if (city.loccnt() < 2) {
            cout << "Add at least two locations first.\n";
            return;
        }
        int a = pickloc("First location number: ");
        int b = pickloc("Second location number: ");
        if (a == b) {
            cout << "A road must join two different locations.\n";
            return;
        }
        int km = readint("Distance (km): ", 1, maxkm);
        if (city.addrd(a, b, km))
            cout << "Road saved.\n";
    }
}

void dsys::travnet(bool usebfs) const {
    int start = pickloc("Start location number: ");
    if (start == -1)
        return;
    int target = readint("Destination number to check (0 to skip): ",
        0, city.loccnt()) - 1;
    if (usebfs)
        city.bfs(start, target);
    else
        city.dfs(start, target);
}

void dsys::route() const {
    int source = pickloc("Source number: ");
    if (source == -1)
        return;
    int destination = pickloc("Destination number: ");
    city.shortest(source, destination);
}

void dsys::minnet() const {
    city.mst();
}

void dsys::cmptree() const {
    cout << "\n--- Current Parcel Index (" << parcels.size() << " parcels) ---\n";
    cout << "BST height: " << bst.height() << "\n";
    cout << "AVL height: " << avl.height() << "\n";
    if (parcels.size() > 0 && parcels.size() <= 20) {
        cout << "\nBST shape (turn your head left):\n";
        bst.shape();
        cout << "\nAVL shape:\n";
        avl.shape();
    }

    cout << "\n--- Experiment: insert keys 1, 2, 3 ... n in sorted order ---\n";
    int n = readint("Enter n (0 to skip): ", 0, maxkey);
    if (n == 0)
        return;
    btree tbst;
    atree tavl;
    for (int key = 1; key <= n; key++) {
        tbst.insert(key, NULL);
        tavl.insert(key, NULL);
    }
    int bstst, avlst;
    tbst.search(n, bstst);
    tavl.search(n, avlst);

    cout << "BST height: " << tbst.height()
        << " | comparisons to find " << n << ": " << bstst << "\n";
    cout << "AVL height: " << tavl.height()
        << " | comparisons to find " << n << ": " << avlst
        << " | rotations used: " << tavl.getrot() << "\n";
}

void dsys::stats() const {
    cout << "\n--- System Statistics ---\n";
    cout << "Customers          : " << customers.size() << "\n";
    cout << "Parcels            : " << parcels.size() << "\n";
    for (int s = reg; s <= deliv; s++)
        cout << "  " << stname(s) << " : " << parcels.countst(s) << "\n";
    cout << "Normal queue size  : " << nque.size() << "\n";
    cout << "Urgent heap size   : " << uheap.size() << "\n";
    cout << "History entries    : " << history.size() << "\n";
    cout << "Undoable operations: " << ustk.size() << "\n";
    cout << "Hash table         : " << ht.getused() << " / "
        << ht.getcap() << " slots used\n";
    cout << "BST / AVL height   : " << bst.height() << " / " << avl.height() << "\n";
    cout << "Locations          : " << city.loccnt() << "\n";
    cout << "Roads              : " << city.rdcnt() << "\n";
}