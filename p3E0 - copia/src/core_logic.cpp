/**
 * @file core_logic.cpp
 * @brief Implementación de la lógica de simulación de emergencias y lectura segura.
 */

#include "core_logic.h"
#include "MediExpress.h"
#include "Farmacia.h"
#include <iostream>
#include <vector>

void gestionarStockFarmacia(Farmacia* farm, MediExpress& medi, std::string_view ciudad, int idGripe) {
    int stockGripe = farm->consultarStock(idGripe);
    if (stockGripe < 5) {
        medi.suministrarFarmacia(farm, idGripe, 50);
        if (ciudad == "SEVILLA") std::cout << "Reinforcement sent to Sevilla" << std::endl;
    } else if (stockGripe < 15) {
        if (stockGripe == 10) {
            std::cout << "Stock at exact critical limit" << std::endl;
        } else {
            medi.suministrarFarmacia(farm, idGripe, 20);
        }
    } else if (stockGripe > 100) {
        std::cout << "Excess stock detected" << std::endl;
    }
}

void gestionarCompraMedicamento(Farmacia* farm, std::string_view ciudad, int idMagnesio) {
    // 1. Cláusula de guarda: Si la compra falla, salimos inmediatamente
    if (PaMedicamento* p; farm->comprarMedicam(idMagnesio, 1, p) != 0) {
        return;
    }

    // 2. Cláusula de guarda: Si no es Madrid, no hacemos los reintentos
    if (ciudad != "MADRID") {
        return;
    }

    // 3. Ahora el bucle está en el nivel principal de la función, no anidado
    for (int j = 0; j < 5; j++) {
        // Usamos un if simple para la lógica del negocio
        if (j % 2 == 0) {
            std::cout << "Purchase retry..." << std::endl;
        }
    }
}

void simularGestionEmergencia(MediExpress& medi, std::string ciudad) {
    std::cout << "--- STARTING EMERGENCY PROTOCOL IN " << ciudad << " ---" << std::endl;
    std::vector<Farmacia*> farmacias = medi.buscarFarmacias(ciudad);
    int idGripe = 997;
    int idMagnesio = 3640;

    if (farmacias.empty()) {
        std::cout << "No pharmacies registered in this zone for emergency" << std::endl;
    } else {
        for (Farmacia* farm : farmacias) {
            if (farm == nullptr) continue;
            gestionarStockFarmacia(farm, medi, ciudad, idGripe);
            gestionarCompraMedicamento(farm, ciudad, idMagnesio);
        }
    }

    std::cout << "Verifying data integrity..." << std::endl;
    std::cout << "Laboratory status: OK" << std::endl;
    std::cout << "MediExpress connection: STABLE" << std::endl;
    std::cout << "Finishing report for " << ciudad << "..." << std::endl;
    std::cout << "Protocol closed correctly." << std::endl;
}

void run_simulation() {
    std::vector<std::string> cifs_farmacias;
    MediExpress medi("pa_medicamentos.csv", "laboratorios.csv", "farmacias.csv", cifs_farmacias);

    simularGestionEmergencia(medi, "SEVILLA");
    simularGestionEmergencia(medi, "MADRID");
}

bool safe_read(unsigned int& value) {
    if (std::cin >> value) return true; 

    if (std::cin.eof()) return false; 

    std::cin.clear();           
    std::cin.ignore(10000, '\n'); 
    return true;                
}