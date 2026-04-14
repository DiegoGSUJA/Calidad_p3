#include "Laboratorio.h"

// Corregido: añadidos std:: a todos los strings
Laboratorio::Laboratorio(int labId, const std::string &nom, const std::string &dir, const std::string &cp, const std::string &loc)
    : id(labId), nombreLab(nom), direccion(dir), codPostal(cp), localidad(loc) {}

Laboratorio& Laboratorio::operator=(const Laboratorio &orig) {
    if (this != &orig) {
        id = orig.id;
        nombreLab = orig.nombreLab;
        direccion = orig.direccion;
        codPostal = orig.codPostal;
        localidad = orig.localidad;
    }
    return *this;
}

// IMPORTANTE: El "const" al final debe estar tanto aquí como en el .h
bool Laboratorio::operator<(const Laboratorio &otro) const {
    return this->id < otro.id;
}

bool Laboratorio::operator>(const Laboratorio &otro) const {
    return this->id > otro.id;
}

bool Laboratorio::operator==(const Laboratorio &otro) const {
    return this->id == otro.id;
}