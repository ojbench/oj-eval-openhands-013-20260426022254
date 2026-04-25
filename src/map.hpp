/**
* implement a container like std::map
*/
#ifndef SJTU_MAP_HPP
#define SJTU_MAP_HPP

// only for std::less<T>
#include <functional>
#include <cstddef>
#include "utility.hpp"
#include "exceptions.hpp"

namespace sjtu {

template<
   class Key,
   class T,
   class Compare = std::less <Key>
   > class map {
  public:
   /**
  * the internal type of data.
  * it should have a default constructor, a copy constructor.
  * You can use sjtu::map as value_type by typedef.
    */
   typedef pair<const Key, T> value_type;
   
  private:
   enum Color { RED, BLACK };
   
   struct Node {
       value_type data;
       Node *left, *right, *parent;
       Color color;
       size_t subtree_size;
       
       Node(const value_type &val, Node *p = nullptr, Color c = RED) 
           : data(val), left(nullptr), right(nullptr), parent(p), color(c), subtree_size(1) {}
   };
   
   Node *root;
   Node *nil;
   size_t map_size;
   Compare comp;
   
   void init() {
       nil = (Node*)operator new(sizeof(Node));
       nil->left = nil->right = nil->parent = nil;
       nil->color = BLACK;
       nil->subtree_size = 0;
       root = nil;
       map_size = 0;
   }
   
   void destroy(Node *node) {
       if (node != nil) {
           destroy(node->left);
           destroy(node->right);
           delete node;
       }
   }
   
   void update_size(Node *node) {
       if (node != nil) {
           node->subtree_size = node->left->subtree_size + node->right->subtree_size + 1;
       }
   }
   
   void left_rotate(Node *x) {
       Node *y = x->right;
       x->right = y->left;
       if (y->left != nil) {
           y->left->parent = x;
       }
       y->parent = x->parent;
       if (x->parent == nil) {
           root = y;
       } else if (x == x->parent->left) {
           x->parent->left = y;
       } else {
           x->parent->right = y;
       }
       y->left = x;
       x->parent = y;
       update_size(x);
       update_size(y);
   }
   
   void right_rotate(Node *y) {
       Node *x = y->left;
       y->left = x->right;
       if (x->right != nil) {
           x->right->parent = y;
       }
       x->parent = y->parent;
       if (y->parent == nil) {
           root = x;
       } else if (y == y->parent->right) {
           y->parent->right = x;
       } else {
           y->parent->left = x;
       }
       x->right = y;
       y->parent = x;
       update_size(y);
       update_size(x);
   }
   
   void insert_fixup(Node *z) {
       while (z->parent->color == RED) {
           if (z->parent == z->parent->parent->left) {
               Node *y = z->parent->parent->right;
               if (y->color == RED) {
                   z->parent->color = BLACK;
                   y->color = BLACK;
                   z->parent->parent->color = RED;
                   z = z->parent->parent;
               } else {
                   if (z == z->parent->right) {
                       z = z->parent;
                       left_rotate(z);
                   }
                   z->parent->color = BLACK;
                   z->parent->parent->color = RED;
                   right_rotate(z->parent->parent);
               }
           } else {
               Node *y = z->parent->parent->left;
               if (y->color == RED) {
                   z->parent->color = BLACK;
                   y->color = BLACK;
                   z->parent->parent->color = RED;
                   z = z->parent->parent;
               } else {
                   if (z == z->parent->left) {
                       z = z->parent;
                       right_rotate(z);
                   }
                   z->parent->color = BLACK;
                   z->parent->parent->color = RED;
                   left_rotate(z->parent->parent);
               }
           }
       }
       root->color = BLACK;
   }
   
   void erase_fixup(Node *x) {
       while (x != root && x->color == BLACK) {
           if (x == x->parent->left) {
               Node *w = x->parent->right;
               if (w->color == RED) {
                   w->color = BLACK;
                   x->parent->color = RED;
                   left_rotate(x->parent);
                   w = x->parent->right;
               }
               if (w->left->color == BLACK && w->right->color == BLACK) {
                   w->color = RED;
                   x = x->parent;
               } else {
                   if (w->right->color == BLACK) {
                       w->left->color = BLACK;
                       w->color = RED;
                       right_rotate(w);
                       w = x->parent->right;
                   }
                   w->color = x->parent->color;
                   x->parent->color = BLACK;
                   w->right->color = BLACK;
                   left_rotate(x->parent);
                   x = root;
               }
           } else {
               Node *w = x->parent->left;
               if (w->color == RED) {
                   w->color = BLACK;
                   x->parent->color = RED;
                   right_rotate(x->parent);
                   w = x->parent->left;
               }
               if (w->right->color == BLACK && w->left->color == BLACK) {
                   w->color = RED;
                   x = x->parent;
               } else {
                   if (w->left->color == BLACK) {
                       w->right->color = BLACK;
                       w->color = RED;
                       left_rotate(w);
                       w = x->parent->left;
                   }
                   w->color = x->parent->color;
                   x->parent->color = BLACK;
                   w->left->color = BLACK;
                   right_rotate(x->parent);
                   x = root;
               }
           }
       }
       x->color = BLACK;
   }
   
   Node* tree_minimum(Node *node) const {
       while (node->left != nil) {
           node = node->left;
       }
       return node;
   }
   
   Node* tree_maximum(Node *node) const {
       while (node->right != nil) {
           node = node->right;
       }
       return node;
   }
   
   Node* find_node(const Key &key) const {
       Node *current = root;
       while (current != nil) {
           if (comp(key, current->data.first)) {
               current = current->left;
           } else if (comp(current->data.first, key)) {
               current = current->right;
           } else {
               return current;
           }
       }
       return nil;
   }
   
   void transplant(Node *u, Node *v) {
       if (u->parent == nil) {
           root = v;
       } else if (u == u->parent->left) {
           u->parent->left = v;
       } else {
           u->parent->right = v;
       }
       v->parent = u->parent;
   }
   
   Node* copy_tree(Node *other_node, Node *other_nil, Node *parent) {
       if (other_node == other_nil) {
           return nil;
       }
       Node *new_node = new Node(other_node->data, parent, other_node->color);
       new_node->subtree_size = other_node->subtree_size;
       new_node->left = copy_tree(other_node->left, other_nil, new_node);
       new_node->right = copy_tree(other_node->right, other_nil, new_node);
       return new_node;
   }
   
  public:
   /**
  * see BidirectionalIterator at CppReference for help.
  *
  * if there is anything wrong throw invalid_iterator.
  *     like it = map.begin(); --it;
  *       or it = map.end(); ++end();
    */
   class const_iterator;
   class iterator {
      private:
       Node *node;
       Node *nil;
       map *container;
       
      public:
       iterator() : node(nullptr), nil(nullptr), container(nullptr) {}
       
       iterator(Node *n, Node *nil_node, map *cont) : node(n), nil(nil_node), container(cont) {}
       
       iterator(const iterator &other) : node(other.node), nil(other.nil), container(other.container) {}

       /**
    * TODO iter++
        */
       iterator operator++(int) {
           iterator tmp = *this;
           ++(*this);
           return tmp;
       }

       /**
    * TODO ++iter
        */
       iterator &operator++() {
           if (node == nil) {
               throw invalid_iterator();
           }
           if (node->right != nil) {
               node = container->tree_minimum(node->right);
           } else {
               Node *p = node->parent;
               while (p != nil && node == p->right) {
                   node = p;
                   p = p->parent;
               }
               node = p;
           }
           return *this;
       }

       /**
    * TODO iter--
        */
       iterator operator--(int) {
           iterator tmp = *this;
           --(*this);
           return tmp;
       }

       /**
    * TODO --iter
        */
       iterator &operator--() {
           if (node == nil) {
               if (container->root == nil) {
                   throw invalid_iterator();
               }
               node = container->tree_maximum(container->root);
               return *this;
           }
           if (node->left != nil) {
               node = container->tree_maximum(node->left);
           } else {
               Node *p = node->parent;
               while (p != nil && node == p->left) {
                   node = p;
                   p = p->parent;
               }
               if (p == nil) {
                   throw invalid_iterator();
               }
               node = p;
           }
           return *this;
       }

       /**
    * a operator to check whether two iterators are same (pointing to the same memory).
        */
       value_type &operator*() const {
           if (node == nil) {
               throw invalid_iterator();
           }
           return node->data;
       }

       bool operator==(const iterator &rhs) const {
           return node == rhs.node && nil == rhs.nil && container == rhs.container;
       }

       bool operator==(const const_iterator &rhs) const {
           return node == rhs.node && nil == rhs.nil;
       }

       /**
    * some other operator for iterator.
        */
       bool operator!=(const iterator &rhs) const {
           return !(*this == rhs);
       }

       bool operator!=(const const_iterator &rhs) const {
           return !(*this == rhs);
       }

       /**
    * for the support of it->first.
    * See <http://kelvinh.github.io/blog/2013/11/20/overloading-of-member-access-operator-dash-greater-than-symbol-in-cpp/> for help.
        */
       value_type *operator->() const {
           if (node == nil) {
               throw invalid_iterator();
           }
           return &(node->data);
       }
       
       friend class map;
       friend class const_iterator;
   };
   
   class const_iterator {
      private:
       Node *node;
       Node *nil;
       const map *container;
       
      public:
       const_iterator() : node(nullptr), nil(nullptr), container(nullptr) {}
       
       const_iterator(Node *n, Node *nil_node, const map *cont) : node(n), nil(nil_node), container(cont) {}
       
       const_iterator(const const_iterator &other) : node(other.node), nil(other.nil), container(other.container) {}

       const_iterator(const iterator &other) : node(other.node), nil(other.nil), container(other.container) {}
       
       const_iterator operator++(int) {
           const_iterator tmp = *this;
           ++(*this);
           return tmp;
       }

       const_iterator &operator++() {
           if (node == nil) {
               throw invalid_iterator();
           }
           if (node->right != nil) {
               node = container->tree_minimum(node->right);
           } else {
               Node *p = node->parent;
               while (p != nil && node == p->right) {
                   node = p;
                   p = p->parent;
               }
               node = p;
           }
           return *this;
       }

       const_iterator operator--(int) {
           const_iterator tmp = *this;
           --(*this);
           return tmp;
       }

       const_iterator &operator--() {
           if (node == nil) {
               if (container->root == nil) {
                   throw invalid_iterator();
               }
               node = container->tree_maximum(container->root);
               return *this;
           }
           if (node->left != nil) {
               node = container->tree_maximum(node->left);
           } else {
               Node *p = node->parent;
               while (p != nil && node == p->left) {
                   node = p;
                   p = p->parent;
               }
               if (p == nil) {
                   throw invalid_iterator();
               }
               node = p;
           }
           return *this;
       }

       const value_type &operator*() const {
           if (node == nil) {
               throw invalid_iterator();
           }
           return node->data;
       }

       bool operator==(const const_iterator &rhs) const {
           return node == rhs.node && nil == rhs.nil && container == rhs.container;
       }

       bool operator==(const iterator &rhs) const {
           return node == rhs.node && nil == rhs.nil;
       }

       bool operator!=(const const_iterator &rhs) const {
           return !(*this == rhs);
       }

       bool operator!=(const iterator &rhs) const {
           return !(*this == rhs);
       }

       const value_type *operator->() const {
           if (node == nil) {
               throw invalid_iterator();
           }
           return &(node->data);
       }
       
       friend class map;
   };

   /**
  * TODO two constructors
    */
   map() {
       init();
   }

   map(const map &other) {
       init();
       root = copy_tree(other.root, other.nil, nil);
       map_size = other.map_size;
   }

   /**
  * TODO assignment operator
    */
   map &operator=(const map &other) {
       if (this != &other) {
           clear();
           root = copy_tree(other.root, other.nil, nil);
           map_size = other.map_size;
       }
       return *this;
   }

   /**
  * TODO Destructors
    */
   ~map() {
       clear();
       operator delete(nil);
   }

   /**
  * TODO
  * access specified element with bounds checking
  * Returns a reference to the mapped value of the element with key equivalent to key.
  * If no such element exists, an exception of type `index_out_of_bound'
    */
   T &at(const Key &key) {
       Node *node = find_node(key);
       if (node == nil) {
           throw index_out_of_bound();
       }
       return node->data.second;
   }

   const T &at(const Key &key) const {
       Node *node = find_node(key);
       if (node == nil) {
           throw index_out_of_bound();
       }
       return node->data.second;
   }

   /**
  * TODO
  * access specified element
  * Returns a reference to the value that is mapped to a key equivalent to key,
  *   performing an insertion if such key does not already exist.
    */
   T &operator[](const Key &key) {
       Node *node = find_node(key);
       if (node != nil) {
           return node->data.second;
       }
       value_type new_pair(key, T());
       pair<iterator, bool> result = insert(new_pair);
       return result.first->second;
   }

   /**
  * behave like at() throw index_out_of_bound if such key does not exist.
    */
   const T &operator[](const Key &key) const {
       return at(key);
   }

   /**
  * return a iterator to the beginning
    */
   iterator begin() {
       if (root == nil) {
           return iterator(nil, nil, this);
       }
       return iterator(tree_minimum(root), nil, this);
   }

   const_iterator cbegin() const {
       if (root == nil) {
           return const_iterator(nil, nil, this);
       }
       return const_iterator(tree_minimum(root), nil, this);
   }

   /**
  * return a iterator to the end
  * in fact, it returns past-the-end.
    */
   iterator end() {
       return iterator(nil, nil, this);
   }

   const_iterator cend() const {
       return const_iterator(nil, nil, this);
   }

   /**
  * checks whether the container is empty
  * return true if empty, otherwise false.
    */
   bool empty() const {
       return map_size == 0;
   }

   /**
  * returns the number of elements.
    */
   size_t size() const {
       return map_size;
   }

   /**
  * clears the contents
    */
   void clear() {
       destroy(root);
       root = nil;
       map_size = 0;
   }

   /**
  * insert an element.
  * return a pair, the first of the pair is
  *   the iterator to the new element (or the element that prevented the insertion),
  *   the second one is true if insert successfully, or false.
    */
   pair<iterator, bool> insert(const value_type &value) {
       Node *z = new Node(value);
       Node *y = nil;
       Node *x = root;
       
       while (x != nil) {
           y = x;
           if (comp(value.first, x->data.first)) {
               x = x->left;
           } else if (comp(x->data.first, value.first)) {
               x = x->right;
           } else {
               delete z;
               return pair<iterator, bool>(iterator(x, nil, this), false);
           }
       }
       
       z->parent = y;
       if (y == nil) {
           root = z;
       } else if (comp(value.first, y->data.first)) {
           y->left = z;
       } else {
           y->right = z;
       }
       
       z->left = nil;
       z->right = nil;
       z->color = RED;
       
       Node *current = z->parent;
       while (current != nil) {
           update_size(current);
           current = current->parent;
       }
       
       insert_fixup(z);
       map_size++;
       return pair<iterator, bool>(iterator(z, nil, this), true);
   }

   /**
  * erase the element at pos.
  *
  * throw if pos pointed to a bad element (pos == this->end() || pos points an element out of this)
    */
   void erase(iterator pos) {
       if (pos.node == nil || pos.container != this) {
           throw invalid_iterator();
       }
       
       Node *z = pos.node;
       Node *y = z;
       Node *x;
       Color y_original_color = y->color;
       
       if (z->left == nil) {
           x = z->right;
           transplant(z, z->right);
       } else if (z->right == nil) {
           x = z->left;
           transplant(z, z->left);
       } else {
           y = tree_minimum(z->right);
           y_original_color = y->color;
           x = y->right;
           if (y->parent == z) {
               x->parent = y;
           } else {
               transplant(y, y->right);
               y->right = z->right;
               y->right->parent = y;
           }
           transplant(z, y);
           y->left = z->left;
           y->left->parent = y;
           y->color = z->color;
       }
       
       Node *current = x->parent;
       while (current != nil) {
           update_size(current);
           current = current->parent;
       }
       
       delete z;
       
       if (y_original_color == BLACK) {
           erase_fixup(x);
       }
       
       map_size--;
   }

   /**
  * Returns the number of elements with key
  *   that compares equivalent to the specified argument,
  *   which is either 1 or 0
  *     since this container does not allow duplicates.
  * The default method of check the equivalence is !(a < b || b > a)
    */
   size_t count(const Key &key) const {
       return find_node(key) != nil ? 1 : 0;
   }

   /**
  * Finds an element with key equivalent to key.
  * key value of the element to search for.
  * Iterator to an element with key equivalent to key.
  *   If no such element is found, past-the-end (see end()) iterator is returned.
    */
   iterator find(const Key &key) {
       Node *node = find_node(key);
       return iterator(node, nil, this);
   }

   const_iterator find(const Key &key) const {
       Node *node = find_node(key);
       return const_iterator(node, nil, this);
   }
};

}

#endif