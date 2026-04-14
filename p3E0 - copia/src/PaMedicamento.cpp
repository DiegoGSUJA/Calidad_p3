#include "PaMedicamento.h"

PaMedicamento::PaMedicamento() : id_num(0), id_alpha(""), nombre(""), serve(nullptr) {}

PaMedicamento::PaMedicamento(int idN, const std::string &idA, const std::string &nom)
    : id_num(idN), id_alpha(idA), nombre(nom), serve(nullptr) {}

PaMedicamento& PaMedicamento::operator=(const PaMedicamento &orig) {
    if (this != &orig) {
        id_num = orig.id_num;
        id_alpha = orig.id_alpha;
        nombre = orig.nombre;
        serve = orig.serve;
    }
    return *this;
}

void PaMedicamento::servidoPor(Laboratorio *lab) {
    this->serve = lab;
}