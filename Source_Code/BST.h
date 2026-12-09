#ifndef BST_H
#define BST_H

#include"Patient.h"

struct BSTNode
{
    Patient data;
    BSTNode*left;
    BSTNode*right;
};

class BST

{

 private:
     BSTNode*root;
     int count;

     BSTNode*insertRec(BSTNode*node,const Patient&p);
     BSTNode*removeRec(BSTNode*node,int id);
     BSTNode*findMin(BSTNode*node)const;

     void inorderRec(BSTNode*node)const;
     void preorderRec(BSTNode*node)const;
     void destroy(BSTNode*node);

      

 public:
    BST();
    ~BST();
    bool insert(const Patient&p);
    bool remove(int id);

    Patient*search(int id)const;

    void inorder()const;
    void preorder()const;

   bool isEmpty()const;
   int size()const;

   
};

#endif