struct Treap {
    Treap *lc = nullptr, *rc = nullptr;
    unsigned pri, size;
    int Key;
    Treap(int Key) :
    pri(rand()), size(1), Key(Key) {}
    void pull();
};
unsigned size(Treap *x) {
    return x ? x->size : 0;
}
void Treap::pull() {
    size = 1u + ::size(lc) + ::size(rc);
}
Treap* merge(Treap* a, Treap* b) {
    if (!a || !b) return a ? a : b;

    if (a->pri < b->pri) {
        a->rc = merge(a->rc, b);
        a->pull();
        return a;
    } else {
        b->lc = merge(a, b->lc);
        b->pull();
        return b;
    }
}
void split(Treap* t, int key, Treap*& a, Treap*& b) {
    if (!t) {
        a = b = nullptr;
    }
    else if (t->key <= key) {
        a = t;
        split(t->rc, key, a->rc, b);
        a->pull();
    }
    else {
        b = t;
        split(t->lc, key, a, b->lc);
        b->pull();
    }
}
Treap* erase(Treap* t, int key) {
    if (!t) return t;

    if (t->key == key) {
        Treap* res = merge(t->lc, t->rc);
        delete t;
        return res;
    }

    if (key < t->key)
        t->lc = erase(t->lc, key);
    else
        t->rc = erase(t->rc, key);

    t->pull();
    return t;
}
int kth(Treap* t, int k) {
    if (!t) return -1;

    int left = t->lc ? t->lc->sz : 0;

    if (k == left + 1) return t->key;
    if (k <= left) return kth(t->lc, k);
    return kth(t->rc, k - left - 1);
}
int rank(Treap* t, int key) {
    if (!t) return 0;

    if (key <= t->key)
        return rank(t->lc, key);
    else {
        int left = t->lc ? t->lc->sz : 0;
        return left + 1 + rank(t->rc, key);
    }
}
