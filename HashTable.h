#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include <string>
#include "Dict.h"
#include "TableEntry.h"
#include "../PRA_2627_P1/ListLinked.h"

template <typename V>
class HashTable : public Dict<V> {

    private:
        int n;                             // * Numero de elementos reales guardados
        int max;                           // * Numero total de cubetas 
        ListLinked<TableEntry<V>>* table;  // * Array dinamico de listas enlazadas

        // * Funcion hash transforma una clave texto en un indice de cubeta 
        int h(std::string key) {
            int suma = 0;
            for (int i = 0; i < key.length(); i++) {
                suma += key[i]; // * Suma el valor numerico ASCII de cada letra
            }
            return suma % max;  // * El modulo evita que el indice se salga del array
        }

    public:
        // * Constructor y destructor
        HashTable(int size) {
            n = 0;
            max = size;
            table = new ListLinked<TableEntry<V>>[size]; // * Crea size listas vacias
        }

        ~HashTable() {
            delete[] table; // ! Siempre delete[] para liberar arrays creados con new[]
        }

        // * Consultas y acceso tipo diccionario
        int capacity() {
            return max; // * Devuelve el numero total de cubetas
        }

        V operator[](std::string key) {
            return search(key); // * Reutiliza search() para buscar o lanzar error
        }

        // * Metodos heredados de Dict<V> 
        V search(std::string key) override {
            int pos = h(key); // * 1. Averigua en que cajon mirar
            int id = table[pos].search(TableEntry<V>(key)); // * 2. Busca solo por clave

            if (id == -1) {
                throw std::runtime_error("Clave no encontrada"); 
            } else {
                return table[pos].get(id).value; // * 3. Saca la ficha y devuelve su valor
            }
        }

        void insert(std::string key, V value) override {
            int pos = h(key);
            int id = table[pos].search(TableEntry<V>(key));

            if (id != -1) {
                throw std::runtime_error("La clave ya existe"); 
            } else {
                table[pos].prepend(TableEntry<V>(key, value)); // * Mete al inicio de la lista
                n++; 
            }
        }

        V remove(std::string key) override {
            int pos = h(key);
            int id = table[pos].search(TableEntry<V>(key));

            if (id == -1) {
                throw std::runtime_error("No se encuentra la clave"); 
            } else {
                TableEntry<V> eliminado = table[pos].remove(id); // * Borra y guarda la ficha
                n--; 
                return eliminado.value;
            }
        }

        int entries() override {
            return n; // * Devuelve cuantos pares clave->valor hay en total
        }

        // * Sobrecarga global para imprimir toda la tabla cubeta a cubeta
        friend std::ostream& operator<<(std::ostream &out, const HashTable<V> &th) {
            out << "HashTable Entradas:" << th.n << ", Capacidad:" << th.max << "\n";
            for (int i = 0; i < th.max; i++) {
                out << "== Cubeta " << i << " ==\n";
                out << th.table[i] << "\n"; // * Llama al operator<< de ListLinked
            }
            return out;
        }
};

#endif
