#ifndef PAMEDICAMENTO_H
#define PAMEDICAMENTO_H

#include <string>
#include "Laboratorio.h"

class PaMedicamento {
private:
    int id_num;
    std::string id_alpha;
    std::string nombre;
    Laboratorio *serve;

public:
    PaMedicamento();
    PaMedicamento(int idN, const std::string &idA, const std::string &nom);
    PaMedicamento(const PaMedicamento &orig) = default;
    virtual ~PaMedicamento() = default;

    PaMedicamento& operator=(const PaMedicamento &orig);

    int get_id_num() const { return id_num; }

    // Definir los operadores AQUÍ dentro soluciona los errores de "no declaration matches"
    friend bool operator<(const PaMedicamento &lhs, const PaMedicamento &rhs) {
        return lhs.id_num < rhs.id_num;
    }

    friend bool operator>(const PaMedicamento &lhs, const PaMedicamento &rhs) {
        return lhs.id_num > rhs.id_num;
    }

    void servidoPor(Laboratorio *lab);
};

#endif