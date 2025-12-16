#include "ThreadedBST.h"

///-----------------------------------------------
/// Erases all nodes in the tree
/// 
void ThreadedBST::eraseTreeNodes(BSTNode* node) {
    if (node == NULL) return;

    // Threaded BST'yi silerken sonsuz döngüye girmemek için 
    // forward traversal (next ile gezinme) yapýyoruz.
    BSTNode* curr = this->min();

    while (curr != NULL) {
        BSTNode* n = this->next(curr);
        delete curr;
        curr = n;
    }
} //end-eraseTreeNodes

///-----------------------------------------------
/// Adds a given key to the BST
/// 
void ThreadedBST::add(int key) {
    BSTNode* newNode = new BSTNode(key);

    // Eðer aðaç boþsa root olarak ekle
    if (root == NULL) {
        root = newNode;
        return;
    }

    BSTNode* curr = root;
    BSTNode* parent = NULL;

    while (true) {
        parent = curr;
        if (key < curr->key) {
            // Sola git
            if (curr->leftLinkType == CHILD) {
                curr = curr->left;
            }
            else {
                // Sola ekle (Thread'i güncelle)
                newNode->left = curr->left; // Predecessor'ý kopyala
                newNode->right = curr;      // Successor ebeveynin kendisi olur
                curr->left = newNode;
                curr->leftLinkType = CHILD;
                break;
            }
        }
        else {
            // Saða git
            if (curr->rightLinkType == CHILD) {
                curr = curr->right;
            }
            else {
                // Saða ekle (Thread'i güncelle)
                newNode->right = curr->right; // Successor'ý kopyala
                newNode->left = curr;         // Predecessor ebeveynin kendisi olur
                curr->right = newNode;
                curr->rightLinkType = CHILD;
                break;
            }
        }
    }
} // end-add

///-----------------------------------------------
/// Removes a given key from the BST (if it exists)
/// 
void ThreadedBST::remove(int key) {
    BSTNode* par = NULL;
    BSTNode* curr = root;
    bool found = false;

    // 1. Silinecek düðümü ve ebeveynini bul
    while (curr != NULL) {
        if (key == curr->key) {
            found = true;
            break;
        }
        par = curr;
        if (key < curr->key) {
            if (curr->leftLinkType == CHILD) curr = curr->left;
            else break;
        }
        else {
            if (curr->rightLinkType == CHILD) curr = curr->right;
            else break;
        }
    }

    if (!found) return;

    // 2. Ýki çocuðu olan durum: Successor ile yer deðiþtir
    if (curr->leftLinkType == CHILD && curr->rightLinkType == CHILD) {
        BSTNode* succ = curr->right;
        BSTNode* succPar = curr;

        // Sað alt aðacýn en soluna (min) git
        while (succ->leftLinkType == CHILD) {
            succPar = succ;
            succ = succ->left;
        }

        // Deðeri kopyala
        curr->key = succ->key;

        // Artýk silinecek düðüm successor oldu
        curr = succ;
        par = succPar;
    }

    // 3. Sýfýr veya Bir çocuklu durumu (Leaf veya tek yönlü child)
    BSTNode* child = NULL; // Çocuða veya thread hedefine iþaret edecek

    // Çocuðu belirle (Varsa child, yoksa NULL - thread mantýðýna göre aþaðýda iþlenecek)
    if (curr->leftLinkType == CHILD) {
        child = curr->left;
    }
    else if (curr->rightLinkType == CHILD) {
        child = curr->right;
    }
    // Eðer iki taraf da THREAD ise child NULL kalýr.

    // Thread baðlantýlarýný onarma iþlemi
    if (curr->leftLinkType == CHILD) {
        // Sol çocuðu var, sað çocuðu yok (veya silinmek üzere yukarýda halledildi)
        // In-order Predecessor'ý bul (sol alt aðacýn en saðý)
        BSTNode* pred = curr->left;
        while (pred->rightLinkType == CHILD) {
            pred = pred->right;
        }
        // Predecessor'ýn sað thread'i silinen düðümü gösteriyordu, 
        // þimdi silinen düðümün sað thread'ini (successor) göstermeli.
        pred->right = curr->right;
    }
    else if (curr->rightLinkType == CHILD) {
        // Sað çocuðu var, sol çocuðu yok
        // In-order Successor'ý bul (sað alt aðacýn en solu)
        BSTNode* succ = curr->right;
        while (succ->leftLinkType == CHILD) {
            succ = succ->left;
        }
        // Successor'ýn sol thread'i silinen düðümü gösteriyordu,
        // þimdi silinen düðümün sol thread'ini (predecessor) göstermeli.
        succ->left = curr->left;
    }

    // Ebeveynin pointer'ýný güncelle
    if (par == NULL) {
        root = child;
    }
    else if (curr == par->left) {
        par->left = child;
        if (child == NULL) {
            // Eðer çocuk yoksa, burasý artýk bir thread olmalý
            par->leftLinkType = THREAD;
            par->left = curr->left; // Predecessor'a geri dönmeli
        }
        else {
            par->leftLinkType = CHILD;
        }
    }
    else {
        par->right = child;
        if (child == NULL) {
            // Eðer çocuk yoksa, burasý artýk bir thread olmalý
            par->rightLinkType = THREAD;
            par->right = curr->right; // Successor'a geri dönmeli
        }
        else {
            par->rightLinkType = CHILD;
        }
    }

    delete curr;
} // end-remove

///-----------------------------------------------
/// Searches a given key in the ThreadedBST
/// 
BSTNode* ThreadedBST::find(int key) {
    BSTNode* curr = root;
    while (curr != NULL) {
        if (key == curr->key) return curr;

        if (key < curr->key) {
            if (curr->leftLinkType == THREAD) return NULL;
            curr = curr->left;
        }
        else {
            if (curr->rightLinkType == THREAD) return NULL;
            curr = curr->right;
        }
    }
    return NULL;
} // end-find

///-----------------------------------------------
/// Returns the minimum key in the ThreadedBST
/// 
BSTNode* ThreadedBST::min() {
    if (root == NULL) return NULL;
    BSTNode* curr = root;
    // Sola doðru gerçek çocuk olduðu sürece git
    while (curr->leftLinkType == CHILD) {
        curr = curr->left;
    }
    return curr;
} // end-min

///-----------------------------------------------
/// Returns the maximum key in the ThreadedBST
/// 
BSTNode* ThreadedBST::max() {
    if (root == NULL) return NULL;
    BSTNode* curr = root;
    // Saða doðru gerçek çocuk olduðu sürece git
    while (curr->rightLinkType == CHILD) {
        curr = curr->right;
    }
    return curr;
} // end-max

///-----------------------------------------------
/// Returns the inorder predecessor
/// 
BSTNode* ThreadedBST::previous(BSTNode* node) {
    if (node == NULL) return NULL;

    // Eðer sol baðlantý bir thread ise, doðrudan predecessor'ý gösterir
    if (node->leftLinkType == THREAD) {
        return node->left;
    }

    // Eðer sol baðlantý gerçek bir çocuksa, sol alt aðacýn en büyüðüne (max) git
    BSTNode* curr = node->left;
    while (curr->rightLinkType == CHILD) {
        curr = curr->right;
    }
    return curr;
} // end-previous

///-----------------------------------------------
/// Returns the inorder successor
/// 
BSTNode* ThreadedBST::next(BSTNode* node) {
    if (node == NULL) return NULL;

    // Eðer sað baðlantý bir thread ise, doðrudan successor'ý gösterir
    if (node->rightLinkType == THREAD) {
        return node->right;
    }

    // Eðer sað baðlantý gerçek bir çocuksa, sað alt aðacýn en küçüðüne (min) git
    BSTNode* curr = node->right;
    while (curr->leftLinkType == CHILD) {
        curr = curr->left;
    }
    return curr;
} // end-next