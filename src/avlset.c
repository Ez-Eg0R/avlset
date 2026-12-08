#include "avlset.h"
#include <stdlib.h>

typedef struct Node {
    int32_t key;
    struct Node* left;
    struct Node* right;
} Node;

struct AvlSet {
    Node* root;
};

static Node* create_node(int32_t key) {
    Node* node = malloc(sizeof(Node));
    if (!node) return NULL;
    node->key = key;
    node->left = NULL;
    node->right = NULL;
    return node;
}

static void free_tree(Node* node) {
    if (node == NULL) return;
    free_tree(node->left);
    free_tree(node->right);
    free(node);
}

AvlSet *avlset_create(void) {
    return calloc(1, sizeof(AvlSet));
}

void avlset_clear(AvlSet *set) {
    if (!set) return;
    free_tree(set->root);
    set->root = NULL;
}

void avlset_insert(AvlSet *set, int32_t key) {
    if (!set) return;
    Node* new_node = create_node(key);
    if (!new_node) return;

    if(set->root == NULL) {
        set->root = new_node;
        return;
    }

    Node* current = set->root;
    Node* parent = NULL;
    
    while (current != NULL) {
        parent = current;
        if(key < current->key) {
            current = current->left;
        } else if (key > current->key) {
            current = current->right;
        } else {
            free(new_node);
            return;
        }
    }

    if (key < parent->key) parent->left = new_node;
    else                   parent->right = new_node;
}

bool avlset_exists(const AvlSet *set, int32_t key) {
    if (!set) return false;
    Node* current = set->root;
    while (current != NULL) {
        if (key == current->key) return true;
        if (key < current->key) current = current->left;
        else                    current = current->right;
    }
    return false;
}

bool avlset_next(const AvlSet *set, int32_t key, int32_t *result) {
    if (!set) return false;
    Node* current = set->root;
    Node* ans = NULL;
    while (current != NULL) {
        if (current->key > key) {
            ans = current;
            current = current->left;
        } else {
            current = current->right;
        }
    }
    if (ans == NULL) return false;
    *result = ans->key;
    return true;
}

bool avlset_prev(const AvlSet *set, int32_t key, int32_t *result){
    if (!set) return false;
    
    Node* current = set->root;
    Node* ans = NULL;
    while (current != NULL) {
        if (current->key < key) {
            ans = current;
            current = current->right;
        } else {
            current = current->left;
        }
    }
    if (ans==NULL) return false;
    *result = ans->key;
    return true;
}

static Node* find_min(Node* node) {
    while (node != NULL && node->left != NULL) {
        node = node ->left;
    }
    return node;
}

static Node* delete_recursive(Node* node, int32_t key) {
    if (node == NULL) return NULL;
    if (key < node->key) {
        node->left =  delete_recursive(node->left, key);
    } else if (key > node->key) {
        node->right = delete_recursive(node->right, key);
    } else {
        if (node->left == NULL) {
            Node* temp = node->right;
            free(node);
            return temp;
        }
        if (node->right == NULL) {
            Node* temp = node->left;
            free(node);
            return temp;
        }
        Node* successor = find_min(node->right);
        node->key = successor->key;
        node->right = delete_recursive(node->right, successor->key);
    }
    return node;
}

void avlset_delete(AvlSet *set, int32_t key) {
    if (!set) return;
    set->root = delete_recursive(set->root, key);
}

void avlset_destroy(AvlSet *set) {
    if (!set)
        return;
    avlset_clear(set);
    free(set);
}

bool avlset_kth(const AvlSet *set, uint32_t k, int32_t *result) {
    (void)set;
    (void)k;
    (void)result;
    return false; /* TODO */
}

uint32_t avlset_rank(const AvlSet *set, int32_t key) {
    (void)set;
    (void)key;
    return 0; /* TODO */
}

uint32_t avlset_range_count(const AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right;
    return 0; /* TODO */
}

int64_t avlset_range_sum(const AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right;
    return 0; /* TODO */
}

void avlset_delete_range(AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right; /* TODO */
}
