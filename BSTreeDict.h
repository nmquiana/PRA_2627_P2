#ifndef BSTREEDICT_H
#define BSTREEDICT_H

#include <ostream>
#include <stdexcept>
#include <string>
#include "Dict.h"
#include "BSTree.h"
#include "TableEntry.h"

template <typename V>
class BSTreeDict : public Dict<V> {

    private:
        BSTree<TableEntry<V>>* tree; 

    public:
        // * Constructor y destructor
        BSTreeDict() {
            tree = new BSTree<TableEntry<V>>();
        }

        ~BSTreeDict() {
            delete tree; // ! Libera la memoria dinamica del arbol
        }

        // * Metodos de Dict<V> delegados directamente al arbol
        void insert(std::string key, V value) override {
            tree->insert(TableEntry<V>(key, value));
        }

        V search(std::string key) override {
            return tree->search(TableEntry<V>(key)).value; // * Busca por clave y saca .value
        }

        V remove(std::string key) override {
            V val = search(key);                   // * Guarda el valor antes de borrar
            tree->remove(TableEntry<V>(key));      // * Borra el nodo del arbol
            return val;                            // * Devuelve el valor guardado
        }

        int entries() override {
            return tree->size();
        }

        // * Sobrecarga de subindice
        V operator[](std::string key) {
            return search(key);
        }

        friend std::ostream& operator<<(std::ostream &out, const BSTreeDict<V> &bs) {
            out << *(bs.tree); // * Desreferencia el puntero (*bs.tree) para imprimir el arbol
            return out;
        }
};

#endif
