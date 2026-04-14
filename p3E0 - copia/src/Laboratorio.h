#ifndef LABORATORIO_H
#define LABORATORIO_H

#include <string>

class Laboratorio {
private:
    int id; 
    std::string nombreLab;
    std::string direccion;
    std::string codPostal;
    std::string localidad;

public:
    Laboratorio() = default;
    Laboratorio(int labId, const std::string &nom, const std::string &dir, const std::string &cp, const std::string &loc);
    Laboratorio(const Laboratorio &orig) = default;
    virtual ~Laboratorio() = default;

    Laboratorio& operator=(const Laboratorio &orig);

    // Estas declaraciones DEBEN estar aquí para que el .cpp funcione
    bool operator<(const Laboratorio &otro) const;
    bool operator>(const Laboratorio &otro) const;
    bool operator==(const Laboratorio &otro) const;

    int getId() const { return id; }
};

#endif