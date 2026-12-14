#ifndef TABLEENTRY_H
#define TABLEENTRY_H

#include <string>
#include <ostream>

template <typename V> 
class TableEntry {
    public:
        std::string key;
        V value;

        
        TableEntry() :key(""){}  //*Constructor con clave vacia y sin valor
        TableEntry(std::string key) : key (key){}  //*Constructor solo con clave
        TableEntry(std::string key, V value): key(key), value(value) {}   //*Constructor completo

        // ! Operadores friend necesitan su propio template <typename W>
        template <typename W>
        friend bool operator==(const TableEntry<W> &te1, const TableEntry<W> &te2);
        template <typename W>
        friend bool operator!=(const TableEntry<W> &te1, const TableEntry<W> &te2);
        template <typename W>
        friend std::ostream& operator<<(std::ostream &out, const TableEntry<W> &te);       
        template <typename W>
        friend bool operator<(const TableEntry<W> &te1, const TableEntry<W> &te2);
        template <typename W>
        friend bool operator>(const TableEntry<W> &te1, const TableEntry<W> &te2);
    };


template <typename V>
bool operator==(const TableEntry<V> &te1, const TableEntry<V> &te2){
    return te1.key == te2.key;
}

template <typename V>
bool operator!=(const TableEntry<V> &te1, const TableEntry<V> &te2){
    return te1.key != te2.key;
}

template <typename V>
std::ostream& operator<<(std::ostream &out, const TableEntry<V> &te){
    out << "clave:" << te.key << "->" << "valor:" << te.value ;
    return out;
}

template <typename V>
bool operator<(const TableEntry<V> &te1, const TableEntry<V> &te2) {
    return te1.key < te2.key;
}

template <typename V>
bool operator>(const TableEntry<V> &te1, const TableEntry<V> &te2) {
    return te1.key > te2.key;
}

#endif