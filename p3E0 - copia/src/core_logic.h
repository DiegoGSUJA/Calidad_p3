/**
 * @file core_logic.h
 * @brief Interfaz de las funciones de simulación y entrada de datos.
 */

#ifndef CORE_LOGIC_H
#define CORE_LOGIC_H

#include <string>
#include "MediExpress.h"

/**
 * @brief Ejecuta la simulación general de la aplicación.
 * Inicializa el sistema con los archivos CSV y simula emergencias en Sevilla y Madrid.
 */
void run_simulation();

/**
 * @brief Simula un protocolo de emergencia en una ciudad específica.
 * @param medi Referencia al objeto principal de la aplicación.
 * @param ciudad Nombre de la ciudad a simular (ej. SEVILLA, MADRID).
 */
void simularGestionEmergencia(MediExpress& medi, std::string ciudad);

/**
 * @brief Lee un entero sin signo de la entrada estándar de forma segura.
 * @param value Referencia donde se almacenará el valor leído.
 * @return true si la lectura fue exitosa o hubo error de tipo, false si se alcanzó EOF.
 */
bool safe_read(unsigned int& value);

#endif