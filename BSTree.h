#ifndef BSTREE_H
#define BSTREE_H

#include <ostream>
#include <stdexcept>
#include "BSNode.h"

template <typename T> 
class BSTree {
    private:
        int nelem;        
        BSNode<T> *root;  // !Puntero al nodo raiz (puerta de entrada)

        // * Busqueda recursiva baja por izq o der segun el valor de e
        BSNode<T>* search(BSNode<T>* n, T e) const {
            if (n == nullptr) {
                throw std::runtime_error("Elemento no encontrado"); 
            } else if (e < n->elem) {
                return search(n->left, e);  
            } else if (e > n->elem) {
                return search(n->right, e); 
            } else {
                return n; 
            }
        }

        // *Insertar un nodo nuevo
        BSNode<T>* insert(BSNode<T>* n, T e){
            if( n == nullptr){
                nelem++;                     // *Aumenta el contador antes
                return new BSNode<T> (e);    // *Crea el nodo y sale devolviendolo
            }else if(e == n->elem){
                throw std::runtime_error("Elemento existente");
            }else if (e < n->elem){      
                n->left=insert(n->left, e);  // !Hay que enganchar primer la rama actualizada
            }else if (e > n->elem){
                n->right = insert(n->right, e);
            }
            return n;
        }
        
        void print_inorder(std::ostream &out, BSNode<T>* n) const {
            if ( n != nullptr){
                print_inorder( out, n->left); //! Recorro el lado menor
                out << n->elem << " ";         //! Voy hacia la raiz 
                print_inorder(out, n->right); //! Recorro el lado mayor
            }
        }

        // * Eliminacion recursiva: busca el nodo y gestiona 2 hijos o 1/0 hijos
        BSNode<T>* remove(BSNode<T>* n, T e){
            if(n == nullptr){
                throw std::runtime_error("Elemento no encontrado");
            }else if(e < n->elem){
                n->left = remove(n->left, e);   // * Baja por la izquierda
            }else if(e > n->elem){
                n->right = remove(n->right, e); // * Baja por la derecha
            }else{
                // * tiene dos hijos 
                if (n->left != nullptr && n->right != nullptr){
                    n->elem = max(n->left);         // * Copia el mayor de la izquierda
                    n->left = remove_max(n->left);  // * Borra ese nodo duplicado
                    nelem--;
                }else{ // * tiene 1 hijo o 0 hijos (hoja)
                    BSNode<T>* aux = n;
                    n = (n->left != nullptr) ? n->left : n->right; // * Sube su unico hijo
                    delete aux; // ! Libera el nodo borrado de memoria
                    nelem--;
                }
            }
            return n;
        }

        // !Devuelve el valor maximo del arbol
        T max (BSNode<T>* n) const{
            if( n == nullptr){
                throw std::runtime_error ("Ningun elemento encontrado");
            }else if(n->right != nullptr){
                return max(n->right);
            }else{
                return n->elem;
            }
        }

        // !Elimina el nodo max de n y devuelve el arbol actualizado
        BSNode<T>* remove_max(BSNode<T>* n){
            if (n->right == nullptr){
                BSNode<T>* aux = n->left; // *Guarda el posible hijo izq
                delete n;                 // *Libera memoria del nodo max
                return aux;
            }else{
                n->right = remove_max (n->right);
                return n;
            }
        }

        void delete_cascade(BSNode<T>* n) {
            if (n != nullptr) {
                delete_cascade(n->left);
                delete_cascade(n->right);
                delete n;
            }
        }

	/*Metodo recursivo contar hojas
	int num_leaves(BSNode<T>* n)const {
	    if (n == nulptr) return 0;
	    if(n->left == nullptr && n->right == nulptr) {
		return -1;
	    }
	return num_leaves(n->left) + num_leaves(n->right);
	}*/

    public:    
        // * Constructor y consulta de tamaño
        BSTree() : root(nullptr), nelem(0) {}

        int size() const {
            return nelem;
        }

        // * Lanzadera publica arranca la busqueda desde root y extrae el dato
        T search(T e) const {
            return search(root, e)->elem;
        }

        // * Sobrecarga de subindice reutiliza el search publico
        T operator[](T e) const {
            return search(e);
        }
        
        // * Actualiza el root por si el arbol = nullptr y es el primer nodo
        void insert (T e){
            root = insert(root, e);        }

        friend std::ostream& operator << (std::ostream &out, const BSTree<T> &bst){
            bst.print_inorder(out, bst.root);
            return out;
        }

        // * Lanzadera publica  actualiza root por si borramos la raiz
        void remove (T e){
            root = remove (root, e);
        }

        ~BSTree() {
            delete_cascade(root);
        }

	/*int num_leaves() const{
	    return num_leaves(root);
	}*/
};

#endif
