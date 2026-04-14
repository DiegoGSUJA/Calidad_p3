/**
 * @file Stock.h
 * @author Diego Gómez Sánchez and Emma Melero Reche
 * @brief Header of the Stock class.
 * @version 0.1
 * @date 2026-03-02
 * * @copyright Copyright (c) 2026
 */

#ifndef EEDD_PRACTICAS_STOCK_H
#define EEDD_PRACTICAS_STOCK_H

#include "PaMedicamento.h"

/**
 * @brief Class that represents the stock of a medicine in a pharmacy.
 */
class Stock {
private:
    int id_paMed;          ///< ID of the medicine.
    int num_stock;         ///< Number of units in stock.
    PaMedicamento *number; ///< Pointer to the PaMedicamento object.

public:
    Stock();
    Stock(int num_stock, PaMedicamento *number);
    explicit Stock(int id_paMed);
    Stock(const Stock &orig);
    
    /**
     * @brief Destructor virtual (evita errores de undefined reference a ~Stock)
     */
    virtual ~Stock(); 

    Stock& operator=(const Stock &orig);

    /**
     * @brief Operador de comparación necesario para usar Stock en contenedores ordenados.
     */
    friend bool operator<(const Stock &lhs, const Stock &rhs) {
        return lhs.id_paMed < rhs.id_paMed;
    }

    void incrementa(int n);
    void decrementa(int n);
    int getid_pa_Med() const;
    PaMedicamento* getPaMedicamento() const { return number; }
    int getnum_stock() const;
};

#endif //EEDD_PRACTICAS_STOCK_H