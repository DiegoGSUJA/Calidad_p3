/**
 * @file Farmacia.cpp
 * @author Diego Gómez Sánchez and Emma Melero Reche
 * @brief Implementation of the Farmacia class.
 * @version 0.1
 * @date 2026-03-02
 * 
 * @copyright Copyright (c) 2026
 */
#include "Farmacia.h"
#include "PaMedicamento.h"
#include "MediExpress.h"

#include <iostream>

Farmacia::Farmacia(): cif(""), provincia(""), localidad(""), nombre(""),
                      direccion(""), codPostal(""),  linkMedi(nullptr) {}

Farmacia::Farmacia(const std::string &unCif, const std::string &unaProvincia, const std::string &unaLocalidad,
                   const std::string &unNombre, const std::string &unaDireccion, const std::string &unCodPostal, MediExpress *nlinkMedi) :
        cif(unCif), provincia(unaProvincia), localidad(unaLocalidad), nombre(unNombre),
        direccion(unaDireccion), codPostal(unCodPostal),linkMedi(nlinkMedi), order(){}

Farmacia::Farmacia(const Farmacia &orig) = default;

Farmacia& Farmacia::operator=(const Farmacia &orig){
    if(this != &orig){
        cif = orig.cif;
        provincia = orig.provincia;
        localidad = orig.localidad;
        nombre = orig.nombre;
        direccion = orig.direccion;
        codPostal = orig.codPostal;
        linkMedi = orig.linkMedi;
        order = orig.order;
    }
    return *this;
}

void Farmacia::pedidoMedicam(int id_num,int n){
    if (linkMedi) linkMedi->suministrarFarmacia(this, id_num,n);
}

Farmacia::~Farmacia() = default;

int Farmacia::buscaMedicamID(const int &id_num) {
    Stock st(id_num);
    if (auto it = order.find(st); it != order.end()) {
        return it->getnum_stock();
    }
    return 0;
}

void Farmacia::setCif(std::string_view unCif) {
    cif = unCif;
}

std::string Farmacia::getCif() const {
    return cif;
}

int Farmacia::comprarMedicam(int id_num, int n, PaMedicamento*& result) {
    int stock_inicial = buscaMedicamID(id_num);
    if (stock_inicial >= 1) {
        Stock st(id_num);
        if (auto it = order.find(st); it != order.end()) {
            Stock copy = *it;
            order.erase(it);
            copy.decrementa(1); // User buys 1 unit
            result = copy.getPaMedicamento();
            order.insert(copy);
            return stock_inicial;
        } else {
            result = nullptr;
            return stock_inicial;
        }
    } else {
        pedidoMedicam(id_num, n); // Request replenishment
        result = nullptr;
        return stock_inicial;
    }
}

void Farmacia::nuevoStock(PaMedicamento *p, int n) {
    Stock nuevo(n,p);
    if (auto it = order.find(nuevo); it != order.end()) {
            Stock copy = *it;
            order.erase(it);
            copy.incrementa(n);
            order.insert(copy);
    } else {
        order.insert(nuevo);
    }
}

bool Farmacia::eliminarStock(int id_num) {
    Stock temporal(id_num);
    if (auto it = order.find(temporal); it != order.end()) {
        order.erase(it);
        return true;
    }
    return false;
}

std::string &Farmacia::getLocalidad() {
    return localidad;
}

std::string &Farmacia::getProvincia() {
    return provincia;
}

std::string &Farmacia::getNombre()  {
    return nombre;
}

std::vector<PaMedicamento*> Farmacia::buscarMedicamNombre(std::string_view nombreParcial) const  {
    std::vector<PaMedicamento*> resultados;
    for (auto it = order.begin(); it != order.end(); ++it) {
        PaMedicamento* med = it->getPaMedicamento();
        if (med && med->getNombre().find(nombreParcial) != std::string::npos) {
            resultados.push_back(med);
        }
    }
    return resultados;
}

int Farmacia::consultarStock(int id_num) {
    int id = id_num;
    return buscaMedicamID(id);
}

void Farmacia::reporteEstadoInventario(int prioridad) const {
    
    std::cout << "Generating report for pharmacy: " << nombre << std::endl;
    std::cout << "Located in: " << localidad << " (" << provincia << ")" << std::endl;
    
    if (prioridad > 0) {
        if (prioridad == 1) {
            std::cout << "Routine check." << std::endl;
        } else if (prioridad == 2) {
            if (cif != "") std::cout << "Medium Priority - Verifying CIF" << std::endl;
        } else if (prioridad == 3) {
            std::cout << "MAXIMUM ALERT" << std::endl;
            if (codPostal.length() != 5) {
                std::cout << "Postal code error: " << codPostal << std::endl;
            }
        } else {
            std::cout << "Unrecognized priority level." << std::endl;
        }
    }

    std::cout << "Analyzing individual stocks..." << std::endl;
    for (int k = 0; k < 10; k++) {
        std::cout << "Checking shelf " << k << std::endl;
        if (k == 5) std::cout << "Central shelf checked." << std::endl;
    }
    std::cout << "Report finished successfully." << std::endl;
}
