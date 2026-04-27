#include <stdio.h>
#include <stdlib.h>
#define MAX(a,b) ((a)>(b)?(a):(b))
#define FB(a) ((a == NULL)?(-1):(a->fb))


typedef struct no {
    int chave;
    int fb;
    struct no *pai;
    struct no *esq;
    struct no *dir;
} no;


typedef struct {
    no *raiz;
} arvore;


no* tree_insert(arvore *t, no *z) {
    no *x, *y;

    x = t->raiz;
    y = NULL;
    while(x != NULL) {
        y = x;
        if(z->chave < x->chave){
            x = x->esq;
        }else{
            x = x->dir;
        }
    }
    z->pai = y;
    if(y == NULL){
        t->raiz = z;
    } else if(z->chave < y->chave){
        y->esq = z;
    } else{
        y->dir = z;
    }
    return y;
}


void transplant(arvore *t, no *u, no *v) {
    if(u->pai == NULL){
        t->raiz = v;
    }else if(u == u->pai->esq){
        u->pai->esq = v;
    }else {
        u->pai->dir = v;
    }
    if(v != NULL){
        v->pai = u->pai;
    }
}

no* tree_minimum(no *x) {
    while(x->esq != NULL){
        x = x->esq;
    }
    return x;
}


no* tree_delete(arvore *t, no *z) {
    no *x, *y;

    x = z->pai;
    if(z->esq == NULL)
        transplant(t, z, z->dir);
    else if(z->dir == NULL)
        transplant(t, z, z->esq);
    else {
        y = tree_minimum(z->dir);
        x = y->pai;
        if(y != z->dir) {
            transplant(t, y, y->dir);
            y->dir = z->dir;
            y->dir->pai = y;
        }
        transplant(t, z, y);
        y->esq = z->esq;
        y->esq->pai = y;
    }
    return x;
}


no* rot_esq(no *p) {
    no *q;

    q = p->dir;
    if(q->fb == 0){
        p->fb--;
    }else if(q->fb == 1){
        p->fb = p->fb -2;
    }
    q->fb--;

    p->dir = q->esq;
    if(p->dir)
        p->dir->pai = p;
    q->esq = p;
    q->pai = p->pai;
    p->pai = q;    
    return q;
}


no* rot_dir(no *p) {
    no *q;
    q = p->esq;

    if(q->fb == 0){
        p->fb++;
    }else if(q->fb == -1){
        p->fb = p->fb +2;
    }
    q->fb++;

    p->esq = q->dir;
    if(p->esq){
        p->esq->pai = p;
    }
    q->dir = p;
    q->pai = p->pai;
    p->pai = q;    

    return q;
}

no* rot_esqdir(no *p) {
    no *q, *r;

    q = p->esq;
    r = q->dir;
    p->fb = p->fb + 2;
    q->fb--;

    p->esq = r->dir;
    if(p->esq){
        p->esq->pai = p;
    }
    q->dir = r->esq;
    if(q->dir){
        q->dir->pai = q;
    }
    r->esq = q;
    r->dir = p;
    r->pai = p->pai;
    p->pai = r;
    q->pai = r;
    return r;
}


no* rot_diresq(no *p) {
    no *q, *r;
    
    q = p->dir;
    r = q->esq;
    p->fb = p->fb - 2;
    q->fb++;
    p->dir = r->esq;
    if(p->dir){
        p->dir->pai = p;
    }
    q->esq = r->dir;
    if(q->esq){
        q->esq->pai = q;
    }
    r->dir = q;
    r->esq = p;
    r->pai = p->pai;
    p->pai = r;
    q->pai = r;

    return r;
}

no* avl_balance(no *x) {
    no *y = x;

    if(x->fb == 0){
        y = NULL;
    }else if(x->fb < -1){
        if(x->esq->fb == 1){
            y = rot_esqdir(x);
        } else{
            y = rot_dir(x);
        }
    }else if(x->fb > 1){
        if(x->dir->fb == -1){
            y = rot_diresq(x);
        } else{
            y = rot_esq(x);
        }
    }

    return y;
} 

void troca_filho(arvore *t, no *u, no *v) {
    if(v->pai == NULL){
        t->raiz = v;
    }else if(u == v->pai->esq){
        v->pai->esq = v;
    }else{
        v->pai->dir = v;
    }
}  

void avl_insert(arvore *t, no *z){
    no *x, *y;
    
    z->fb = 0;
    x = tree_insert(t, z);

    while(x != NULL){
        
        if(z->pai->esq == z){
            x->fb--;
        } else{
            x->fb++;
        } 
        y = avl_balance(x);
        if(!y){
            return;
        }
        if(y != x){
            troca_filho(t, x, y);
            break;
        }
        
        z = x;
        x = x->pai;        
    }
}

void ajusta_fb(no *f, no *x){
    if(!f || !x){
        return;
    }
    
    if(f->pai->esq == f){
        x->fb++;
    }else{
        x->fb--;
    }
}
void tree_walk(struct no *x){

    if(!x){
        return;
    }
    tree_walk(x->esq);
    printf("chave: %d, fb: %d \n", x->chave, x->fb);
    tree_walk(x->dir);

}

void avl_delete(arvore *t, no *z){
    no *x, *y, *f;
    
    if(z->esq && z->dir){
        f = tree_minimum(z->dir);
        f->fb = z->fb +1;

    } else{
        f = z;
    }

    x = f->pai;
    ajusta_fb(f, x);
    tree_delete(t, z);
    
    if(x->fb == -1 || x->fb == 1){
        return;
    }

    while(x != NULL){

        if(x->fb != 1 && x->fb != -1){
            y = avl_balance(x);
            if(y && y != x){
                troca_filho(t, x, y);
                x = y;
            }
        }
        ajusta_fb(x, x->pai);
        x = x->pai;
    }
    
}


struct no *tree_search(struct no *x, int chave){

    if(!x || x->chave == chave){
        return x;
    }
    if(x->chave < chave){ 
        if(!x->dir){
            return x;
        } 
        return tree_search(x->dir, chave);
    } else{
        if(!x->esq){
            return x;
        }
        return tree_search(x->esq, chave);
    }
    
}
