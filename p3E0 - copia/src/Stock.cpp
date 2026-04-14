/**
 * @file Stock.cpp
 * @author Diego Gómez Sánchez and Emma Melero Reche
 * @brief Implementation of the Stock class.
 * @version 0.1
 * @date 2026-03-02
 * * @copyright Copyright (c) 2026
 */
#include "Stock.h"

Stock::Stock() : id_paMed(0), num_stock(0), number(nullptr) {}

Stock::Stock(int id_paMed) : id_paMed(id_paMed), num_stock(0), number(nullptr) {}

Stock::Stock(int num_stock, PaMedicamento *number)
    : id_paMed(number ? number->get_id_num() : 0), num_stock(num_stock), number(number) {}

Stock::Stock(const Stock &orig) = default;

/**
 * @brief Destructor. No libera 'number' porque es una agregación (no somos dueños del puntero).
 */
Stock::~Stock() = default;

Stock &Stock::operator=(const Stock &orig) {
    if (this != &orig) {
        id_paMed = orig.id_paMed;
        num_stock = orig.num_stock;
        number = orig.number;
    }
    return *this;
}

/**
 * @brief Implementación del operador menor que.
 * Compara los IDs de los medicamentos para permitir ordenación.
 */
// operator< is now a hidden friend declared in Stock.h

void Stock::incrementa(int n) {
    num_stock += n;
}

void Stock::decrementa(int n) {
    if (n <= 0) return;
    if (n >= num_stock) num_stock = 0;
    else num_stock -= n;
}

int Stock::getid_pa_Med() const {
    return id_paMed;
}

int Stock::getnum_stock() const {
    return num_stock;
}