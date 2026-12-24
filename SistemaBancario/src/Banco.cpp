#include "Banco.hpp"
#include "Utils.hpp"
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

Banco::Banco(const std::string& nombre)
    : nombre(nombre),
      adminSemilla(std::make_shared<Admin>("admin", "admin123", "Administrador Principal")),
      nextNumeroCuenta(1001),
      nextPqrId(1) {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    inicializarConvenios();
}

void Banco::inicializarConvenios() {
    convenios = {
        {1, "SERVICIO", "Energia Electrica", "CONV-ENE-01", 95000.0},
        {2, "SERVICIO", "Acueducto y Alcantarillado", "CONV-ACU-02", 68000.0},
        {3, "SERVICIO", "Internet Hogar Fibra", "CONV-INT-03", 89900.0},
        {4, "OBLIGACION", "Tarjeta de Credito Propia", "TC-0001", 350000.0},
        {5, "OBLIGACION", "Credito de Consumo", "CRED-2026", 420000.0},
        {6, "IMPUESTO", "Planilla Seguridad Social (PILA)", "PILA-2026", 280000.0},
        {7, "IMPUESTO", "Impuesto Predial", "PRED-2026", 510000.0},
        {8, "COMERCIO", "Comercio PSE / QR Demo", "PSE-DEMO", 55000.0}
    };
}

std::shared_ptr<Cuenta> Banco::buscarCuentaGlobal(const std::string& numeroCuenta) {
    for (auto& cli : clientes) {
        auto c = cli->buscarCuenta(numeroCuenta);
        if (c) return c;
    }
    return nullptr;
}

void Banco::ejecutar() {
    while (true) {
        std::cout << "\n=====================================\n";
        std::cout << "      " << nombre << "\n";
        std::cout << "=====================================\n";
        std::cout << "1. Iniciar sesion\n";
        std::cout << "0. Salir\n";
        int op = leerEntero("Opcion: ", 0, 1);
        if (op == 0) {
            std::cout << "Cerrando sistema. Hasta pronto.\n";
            break;
        }
        std::string user = leerLinea("Usuario: ");
        std::string pass = leerLinea("Contrasena: ");

        if (adminSemilla->autenticar(user, pass)) {
            menuAdmin();
            continue;
        }
        bool autenticado = false;
        for (auto& t : trabajadores) {
            if (t->autenticar(user, pass)) {
                autenticado = true;
                menuTrabajador(t);
                break;
            }
        }
        if (autenticado) continue;

        for (auto& c : clientes) {
            if (c->autenticar(user, pass)) {
                autenticado = true;
                c->notificar("Inicio de sesion exitoso en consola.");
                menuCliente(c);
                break;
            }
        }
        if (!autenticado) {
            std::cout << "Credenciales invalidas o usuario inactivo.\n";
        }
    }
}

void Banco::menuAdmin() {
    while (true) {
        std::cout << "\n--- MENU ADMINISTRADOR ---\n";
        std::cout << "1. Crear trabajador\n";
        std::cout << "2. Listar trabajadores\n";
        std::cout << "3. Desactivar trabajador\n";
        std::cout << "0. Cerrar sesion\n";
        int op = leerEntero("Opcion: ", 0, 3);
        if (op == 0) break;

        if (op == 1) {
            std::string u = leerLinea("Usuario trabajador: ");
            std::string p = leerLinea("Clave: ");
            std::string n = leerLinea("Nombre completo: ");
            std::string cargo = leerLinea("Cargo: ");
            trabajadores.push_back(std::make_shared<Trabajador>(u, p, n, cargo));
            std::cout << "Trabajador creado exitosamente.\n";
        } else if (op == 2) {
            if (trabajadores.empty()) {
                std::cout << "No hay trabajadores registrados.\n";
            } else {
                for (const auto& t : trabajadores) {
                    std::cout << "Usuario: " << t->getUsername()
                              << " | Nombre: " << t->getNombreCompleto()
                              << " | Cargo: " << t->getCargo()
                              << " | Estado: " << (t->estaActivo() ? "ACTIVO" : "INACTIVO") << "\n";
                }
            }
        } else if (op == 3) {
            std::string u = leerLinea("Usuario del trabajador a desactivar: ");
            bool ok = false;
            for (auto& t : trabajadores) {
                if (t->getUsername() == u) {
                    t->setActivo(false);
                    ok = true;
                    break;
                }
            }
            std::cout << (ok ? "Trabajador desactivado.\n" : "Trabajador no encontrado.\n");
        }
    }
}

void Banco::menuTrabajador(const std::shared_ptr<Trabajador>& trab) {
    while (true) {
        std::cout << "\n--- MENU TRABAJADOR (" << trab->getNombreCompleto() << ") ---\n";
        std::cout << "1. Crear cliente\n";
        std::cout << "2. Abrir producto (Ahorros / Corriente)\n";
        std::cout << "3. Listar clientes y cuentas\n";
        std::cout << "4. Bloquear / Desbloquear cuenta\n";
        std::cout << "5. Atender PQR\n";
        std::cout << "6. Ejecutar procesos simulados (Intereses y Canjes)\n";
        std::cout << "0. Cerrar sesion\n";
        int op = leerEntero("Opcion: ", 0, 6);
        if (op == 0) break;

        if (op == 1) {
            std::string u = leerLinea("Usuario cliente: ");
            std::string p = leerLinea("Clave cliente: ");
            std::string n = leerLinea("Nombre completo: ");
            std::string doc = leerLinea("Documento: ");
            std::string mail = leerLinea("Correo: ");
            std::string tel = leerLinea("Telefono: ");
            clientes.push_back(std::make_shared<Cliente>(u, p, n, doc, mail, tel));
            std::cout << "Cliente creado exitosamente.\n";
        } else if (op == 2) {
            std::string u = leerLinea("Usuario del cliente: ");
            std::shared_ptr<Cliente> target = nullptr;
            for (auto& c : clientes) {
                if (c->getUsername() == u) target = c;
            }
            if (!target) {
                std::cout << "Cliente no encontrado.\n";
                continue;
            }
            std::cout << "Tipo de producto: 1. Ahorros | 2. Corriente\n";
            int tipo = leerEntero("Seleccione: ", 1, 2);
            double saldoIni = leerDouble("Saldo inicial: $", 0.0);
            std::string num = std::to_string(nextNumeroCuenta++);
            if (tipo == 1) {
                auto ca = std::make_shared<CuentaAhorros>(num, target->getNombreCompleto(), saldoIni);
                target->agregarCuenta(ca);
                std::cout << "Cuenta de AHORROS creada: " << num << "\n";
            } else {
                double cupo = leerDouble("Cupo de sobregiro aprobado: $", 0.0);
                auto cc = std::make_shared<CuentaCorriente>(num, target->getNombreCompleto(), saldoIni, cupo);
                target->agregarCuenta(cc);
                std::cout << "Cuenta CORRIENTE creada: " << num << "\n";
            }
        } else if (op == 3) {
            if (clientes.empty()) {
                std::cout << "No hay clientes registrados.\n";
                continue;
            }
            for (const auto& c : clientes) {
                std::cout << "\nCliente: " << c->getNombreCompleto()
                          << " (" << c->getUsername() << ") Doc: " << c->getDocumento() << "\n";
                if (c->getCuentas().empty()) {
                    std::cout << "  Sin productos.\n";
                }
                for (const auto& cta : c->getCuentas()) {
                    std::cout << "  ";
                    cta->mostrarResumenProducto();
                }
            }
        } else if (op == 4) {
            std::string num = leerLinea("Numero de cuenta: ");
            auto cta = buscarCuentaGlobal(num);
            if (!cta) {
                std::cout << "Cuenta no encontrada.\n";
                continue;
            }
            int acc = leerEntero("1. Bloquear | 2. Desbloquear: ", 1, 2);
            cta->setEstado(acc == 1 ? EstadoCuenta::BLOQUEADA : EstadoCuenta::ACTIVA);
            std::cout << "Estado actualizado a " << cta->getEstadoString() << ".\n";
        } else if (op == 5) {
            if (pqrs.empty()) {
                std::cout << "No hay PQR radicadas.\n";
                continue;
            }
            for (const auto& p : pqrs) {
                std::cout << "[" << p.id << "] " << p.usuarioCliente << " | " << p.tipo
                          << " | Estado: " << p.estado << " | " << p.descripcion << "\n";
            }
            int id = leerEntero("ID PQR a atender (0 cancelar): ", 0);
            if (id == 0) continue;
            for (auto& p : pqrs) {
                if (p.id == id) {
                    p.estado = leerLinea("Nuevo estado (EN_PROCESO/RESUELTA): ");
                    p.respuesta = leerLinea("Respuesta: ");
                    std::cout << "PQR actualizada.\n";
                    break;
                }
            }
        } else if (op == 6) {
            double totalInt = 0.0;
            int totalCanjes = 0;
            for (auto& c : clientes) {
                for (auto& cta : c->getCuentas()) {
                    if (auto ca = std::dynamic_pointer_cast<CuentaAhorros>(cta)) {
                        totalInt += ca->abonarIntereses();
                    }
                    totalCanjes += cta->aplicarCanjesPendientes();
                }
            }
            std::cout << std::fixed << std::setprecision(2)
                      << "Procesos ejecutados. Intereses abonados: $" << totalInt
                      << " | Canjes aplicados: " << totalCanjes << "\n";
        }
    }
}

void Banco::menuCliente(const std::shared_ptr<Cliente>& cli) {
    while (true) {
        std::cout << "\n--- MENU CLIENTE (" << cli->getNombreCompleto() << ") ---\n";
        std::cout << "1. Gestion y consulta de cuentas\n";
        std::cout << "2. Transferencias y movimientos\n";
        std::cout << "3. Pagos y recaudos\n";
        std::cout << "4. Funciones por tipo de cuenta (Ahorros/Corriente)\n";
        std::cout << "5. Gestion de tarjeta debito\n";
        std::cout << "6. Seguridad, alertas, PQR y cierre\n";
        std::cout << "0. Cerrar sesion\n";
        int op = leerEntero("Opcion: ", 0, 6);
        if (op == 0) break;

        switch (op) {
            case 1: subMenuCuentas(cli); break;
            case 2: subMenuTransferencias(cli); break;
            case 3: subMenuPagos(cli); break;
            case 4: subMenuFuncionesPorTipo(cli); break;
            case 5: subMenuTarjeta(cli); break;
            case 6: subMenuSeguridadYSoporte(cli); break;
        }
    }
}

void Banco::subMenuCuentas(const std::shared_ptr<Cliente>& cli) {
    if (cli->getCuentas().empty()) {
        std::cout << "No tienes cuentas asociadas.\n";
        return;
    }
    std::cout << "\n--- MIS CUENTAS ---\n";
    for (const auto& c : cli->getCuentas()) c->mostrarResumenProducto();
    std::string num = leerLinea("Numero de cuenta a gestionar: ");
    auto cta = cli->buscarCuenta(num);
    if (!cta) {
        std::cout << "Cuenta invalida.\n";
        return;
    }
    std::cout << "1. Consultar saldos\n"
              << "2. Historial de movimientos (con filtros)\n"
              << "3. Detalle de movimiento\n"
              << "4. Exportar extracto (.txt / .csv)\n"
              << "5. Exportar certificado (.txt)\n"
              << "6. Cambiar alias / Marcar principal\n";
    int op = leerEntero("Opcion: ", 1, 6);
    if (op == 1) {
        cta->mostrarSaldos();
    } else if (op == 2) {
        std::string fTipo = leerLinea("Filtrar por tipo (DEBITO/CREDITO o Enter para todos): ");
        double minM = leerDouble("Monto minimo (0 para todos): $", 0.0);
        std::string concepto = leerLinea("Buscar por concepto (Enter para omitir): ");
        std::string fecha = leerLinea("Filtrar por fecha YYYY-MM-DD (Enter para omitir): ");
        cta->mostrarHistorial(fTipo, minM, concepto, fecha);
    } else if (op == 3) {
        int idMov = leerEntero("ID del movimiento: ", 1);
        if (!cta->mostrarDetalleMovimiento(idMov)) {
            std::cout << "Movimiento no encontrado.\n";
        }
    } else if (op == 4) {
        int fmt = leerEntero("1. TXT | 2. CSV: ", 1, 2);
        std::string file = (fmt == 1) ? ("extracto_" + num + ".txt") : ("movimientos_" + num + ".csv");
        bool ok = (fmt == 1) ? cta->exportarExtractoTXT(file) : cta->exportarExtractoCSV(file);
        std::cout << (ok ? ("Archivo generado: " + file + "\n") : "Error al generar archivo.\n");
    } else if (op == 5) {
        int tc = leerEntero("Tipo: 1. TITULARIDAD | 2. ESTADO_ACTIVO | 3. TRIBUTARIO: ", 1, 3);
        std::string tipoStr = (tc == 1) ? "TITULARIDAD" : (tc == 2 ? "ESTADO_ACTIVO" : "TRIBUTARIO");
        std::string file = "certificado_" + tipoStr + "_" + num + ".txt";
        bool ok = cta->exportarCertificadoTXT(file, tipoStr);
        std::cout << (ok ? ("Certificado generado: " + file + "\n") : "Error al generar certificado.\n");
    } else if (op == 6) {
        cta->setAlias(leerLinea("Nuevo alias: "));
        int p = leerEntero("Marcar como principal? 1. Si | 2. No: ", 1, 2);
        if (p == 1) {
            for (auto& c : cli->getCuentas()) c->setEsPrincipal(false);
            cta->setEsPrincipal(true);
        }
        std::cout << "Producto actualizado.\n";
    }
}

void Banco::subMenuTransferencias(const std::shared_ptr<Cliente>& cli) {
    std::cout << "\n--- TRANSFERENCIAS ---\n";
    std::cout << "1. Transferencia entre cuentas propias\n";
    std::cout << "2. Transferencia a terceros (mismo banco)\n";
    std::cout << "3. Transferencia interbancaria (ACH / Llave / QR simulado)\n";
    std::cout << "4. Registrar / Listar / Eliminar destinatarios\n";
    std::cout << "5. Programar / Listar / Cancelar transferencias recurrentes\n";
    int op = leerEntero("Opcion: ", 1, 5);

    if (op == 1 || op == 2 || op == 3) {
        std::string origenNum = leerLinea("Cuenta origen: ");
        auto orig = cli->buscarCuenta(origenNum);
        if (!orig) {
            std::cout << "Cuenta origen no encontrada.\n";
            return;
        }
        std::string destStr = leerLinea("Cuenta destino / Llave / Alias: ");
        double monto = leerDouble("Monto: $", 0.01);
        std::string concepto = leerLinea("Concepto: ");

        if (op == 1) {
            auto dest = cli->buscarCuenta(destStr);
            if (!dest) {
                std::cout << "Cuenta destino propia no encontrada.\n";
                return;
            }
            if (orig->retirar(monto, "Transf. propia: " + concepto, "CONSOLA", "TRF-PROP", destStr)) {
                dest->depositar(monto, "Transf. propia recibida: " + concepto, "CONSOLA", "TRF-PROP", origenNum);
                cli->notificar("Transferencia propia realizada por $" + std::to_string(monto), monto);
                std::cout << "Transferencia propia APLICADA.\n";
            } else {
                std::cout << "Transferencia RECHAZADA (fondos insuficientes o cuenta bloqueada).\n";
            }
        } else if (op == 2) {
            auto dest = buscarCuentaGlobal(destStr);
            if (!dest) {
                std::cout << "Cuenta de tercero no encontrada en este banco.\n";
                return;
            }
            if (orig->retirar(monto, "Transf. terceros: " + concepto, "CONSOLA", "TRF-TER", destStr)) {
                dest->depositar(monto, "Transf. recibida: " + concepto, "CONSOLA", "TRF-TER", origenNum);
                cli->notificar("Transferencia a terceros por $" + std::to_string(monto), monto);
                std::cout << "Transferencia a terceros APLICADA.\n";
            } else {
                std::cout << "Transferencia RECHAZADA.\n";
            }
        } else {
            int modo = leerEntero("Canal: 1. ACH (En canje) | 2. Llave/QR (Inmediata): ", 1, 2);
            bool ok = orig->retirar(monto, "Interbancaria: " + concepto,
                                    modo == 1 ? "ACH" : "LLAVE_QR", "INT-" + std::to_string(std::rand() % 99999), destStr);
            if (ok) {
                std::cout << (modo == 1 ? "Operacion ACH registrada (simulada en ciclo).\n"
                                        : "Pago inmediato por Llave/QR APLICADO.\n");
                cli->notificar("Transferencia interbancaria por $" + std::to_string(monto), monto);
            } else {
                std::cout << "Operacion RECHAZADA.\n";
            }
        }
    } else if (op == 4) {
        int sub = leerEntero("1. Registrar | 2. Listar | 3. Eliminar: ", 1, 3);
        if (sub == 1) {
            std::string al = leerLinea("Alias: ");
            std::string tit = leerLinea("Titular: ");
            std::string bco = leerLinea("Banco: ");
            std::string num = leerLinea("Numero cuenta/llave: ");
            bool mismo = (leerEntero("Es del mismo banco? 1. Si | 2. No: ", 1, 2) == 1);
            cli->agregarDestinatario(al, tit, bco, num, mismo);
            std::cout << "Destinatario guardado.\n";
        } else if (sub == 2) {
            for (const auto& d : cli->getDestinatarios()) {
                std::cout << "[" << d.id << "] " << d.alias << " | " << d.titular
                          << " | " << d.banco << " | " << d.numeroCuenta << "\n";
            }
        } else {
            int id = leerEntero("ID a eliminar: ", 1);
            std::cout << (cli->eliminarDestinatario(id) ? "Eliminado.\n" : "No encontrado.\n");
        }
    } else if (op == 5) {
        int sub = leerEntero("1. Programar | 2. Listar | 3. Cancelar: ", 1, 3);
        if (sub == 1) {
            std::string orig = leerLinea("Cuenta origen: ");
            std::string dest = leerLinea("Cuenta destino: ");
            double monto = leerDouble("Monto: $", 0.01);
            std::string freq = leerLinea("Frecuencia (UNICA/QUINCENAL/MENSUAL): ");
            std::string fecha = leerLinea("Fecha programada (YYYY-MM-DD): ");
            cli->agregarProgramada(orig, dest, monto, freq, fecha);
            std::cout << "Transferencia PROGRAMADA registrada.\n";
        } else if (sub == 2) {
            for (const auto& p : cli->getProgramadas()) {
                std::cout << "[" << p.id << "] " << p.cuentaOrigen << " -> " << p.cuentaDestino
                          << " | $" << p.monto << " | " << p.frecuencia << " | " << p.fechaProgramada
                          << " | " << (p.activa ? "PROGRAMADA" : "CANCELADA") << "\n";
            }
        } else {
            int id = leerEntero("ID a cancelar: ", 1);
            std::cout << (cli->cancelarProgramada(id) ? "Cancelada.\n" : "No encontrada.\n");
        }
    }
}

void Banco::subMenuPagos(const std::shared_ptr<Cliente>& cli) {
    std::cout << "\n--- PAGOS Y RECAUDOS ---\n";
    for (const auto& cv : convenios) {
        std::cout << "[" << cv.id << "] (" << cv.categoria << ") " << cv.nombre
                  << " | Ref: " << cv.referencia << " | Valor sugerido: $"
                  << std::fixed << std::setprecision(2) << cv.valorSugerido << "\n";
    }
    int op = leerEntero("1. Pagar convenio | 2. Configurar domiciliacion (debito automatico): ", 1, 2);
    int idCv = leerEntero("ID convenio: ", 1, static_cast<int>(convenios.size()));
    const auto& cv = convenios[idCv - 1];
    std::string numCta = leerLinea("Cuenta de cargo: ");
    auto cta = cli->buscarCuenta(numCta);
    if (!cta) {
        std::cout << "Cuenta no encontrada.\n";
        return;
    }
    if (op == 1) {
        double monto = leerDouble("Monto a pagar: $", 0.01);
        std::string ref = leerLinea("Referencia factura (Enter para usar " + cv.referencia + "): ");
        if (ref.empty()) ref = cv.referencia;
        if (cta->retirar(monto, "Pago " + cv.nombre, cv.categoria, ref, cv.nombre)) {
            cli->notificar("Pago realizado a " + cv.nombre + " por $" + std::to_string(monto), monto);
            std::cout << "Pago APLICADO.\n";
        } else {
            std::cout << "Pago RECHAZADO.\n";
        }
    } else {
        double tope = leerDouble("Tope maximo mensual: $", 1.0);
        int dia = leerEntero("Dia de vencimiento (1-28): ", 1, 28);
        cli->agregarDomiciliacion(numCta, cv.nombre, cv.referencia, tope, dia);
        std::cout << "Domiciliacion autorizada exitosamente.\n";
    }
}

void Banco::subMenuFuncionesPorTipo(const std::shared_ptr<Cliente>& cli) {
    std::string num = leerLinea("Numero de cuenta: ");
    auto cta = cli->buscarCuenta(num);
    if (!cta) {
        std::cout << "Cuenta no encontrada.\n";
        return;
    }
    if (auto ca = std::dynamic_pointer_cast<CuentaAhorros>(cta)) {
        std::cout << "\n--- AHORROS: BOLSILLOS ---\n";
        std::cout << "1. Crear bolsillo | 2. Depositar | 3. Retirar | 4. Listar bolsillos\n";
        int op = leerEntero("Opcion: ", 1, 4);
        if (op == 1) {
            std::string nom = leerLinea("Nombre del bolsillo: ");
            double meta = leerDouble("Meta de ahorro: $", 0.0);
            bool blq = (leerEntero("Bloquear retiro? 1. Si | 2. No: ", 1, 2) == 1);
            ca->crearBolsillo(nom, meta, blq);
            std::cout << "Bolsillo creado.\n";
        } else if (op == 2) {
            ca->listarBolsillos();
            int id = leerEntero("ID bolsillo: ", 1);
            double m = leerDouble("Monto: $", 0.01);
            std::cout << (ca->depositarBolsillo(id, m) ? "Aporte aplicado.\n" : "No se pudo aportar.\n");
        } else if (op == 3) {
            ca->listarBolsillos();
            int id = leerEntero("ID bolsillo: ", 1);
            double m = leerDouble("Monto: $", 0.01);
            std::cout << (ca->retirarBolsillo(id, m) ? "Retiro aplicado.\n" : "No se pudo retirar (bloqueado o saldo insuficiente).\n");
        } else {
            ca->listarBolsillos();
        }
    } else if (auto cc = std::dynamic_pointer_cast<CuentaCorriente>(cta)) {
        std::cout << "\n--- CORRIENTE: CHEQUES Y SOBREGIRO ---\n";
        std::cout << "1. Emitir cheque | 2. Orden de no pago | 3. Pagar cheque | 4. Listar cheques | 5. Ver sobregiro\n";
        int op = leerEntero("Opcion: ", 1, 5);
        if (op == 1) {
            std::string ben = leerLinea("Beneficiario: ");
            double m = leerDouble("Monto: $", 0.01);
            int numCh = cc->emitirCheque(ben, m);
            if (numCh > 0) std::cout << "Cheque #" << numCh << " emitido (EN_CANJE).\n";
            else std::cout << "No hay cupo/saldo suficiente.\n";
        } else if (op == 2) {
            int n = leerEntero("Numero de cheque: ", 1);
            std::cout << (cc->ordenNoPagoCheque(n) ? "Orden de no pago aplicada.\n" : "Cheque no encontrado o no esta en canje.\n");
        } else if (op == 3) {
            int n = leerEntero("Numero de cheque: ", 1);
            std::cout << (cc->pagarCheque(n) ? "Cheque pagado.\n" : "No se pudo pagar.\n");
        } else if (op == 4) {
            cc->listarCheques();
        } else {
            cc->mostrarSobregiro();
        }
    }
}

void Banco::subMenuTarjeta(const std::shared_ptr<Cliente>& cli) {
    std::string num = leerLinea("Numero de cuenta asociada: ");
    auto cta = cli->buscarCuenta(num);
    if (!cta) {
        std::cout << "Cuenta no encontrada.\n";
        return;
    }
    auto& tar = cta->getTarjeta();
    tar.mostrarResumen();
    std::cout << "1. Congelar | 2. Descongelar | 3. Bloqueo definitivo (reposicion)\n"
              << "4. Configurar usos | 5. Configurar topes | 6. Asignar/Cambiar PIN | 7. Generar OTP retiro sin tarjeta\n";
    int op = leerEntero("Opcion: ", 1, 7);
    if (op == 1) { tar.congelar(); std::cout << "Tarjeta congelada.\n"; }
    else if (op == 2) { tar.descongelar(); std::cout << "Tarjeta activa.\n"; }
    else if (op == 3) { tar.bloquearDefinitivo(); std::cout << "Tarjeta bloqueada definitivamente. Solicitud de reposicion generada.\n"; }
    else if (op == 4) {
        bool intl = (leerEntero("Compras internacionales (1 Si / 0 No): ", 0, 1) == 1);
        bool ecom = (leerEntero("E-commerce (1 Si / 0 No): ", 0, 1) == 1);
        bool ctless = (leerEntero("Contactless (1 Si / 0 No): ", 0, 1) == 1);
        tar.configurarUsos(intl, ecom, ctless);
        std::cout << "Configuracion guardada.\n";
    } else if (op == 5) {
        double r = leerDouble("Tope retiro diario: $", 0.0);
        double c = leerDouble("Tope compra diario: $", 0.0);
        double t = leerDouble("Tope transferencia diario: $", 0.0);
        int mx = leerEntero("Max transacciones diarias: ", 1);
        tar.configurarTopes(r, c, t, mx);
        std::cout << "Topes actualizados.\n";
    } else if (op == 6) {
        std::string act = tar.tienePinAsignado() ? leerLinea("PIN actual: ") : "";
        std::string nvo = leerLinea("Nuevo PIN (4 digitos): ");
        std::cout << (tar.asignarOCambiarPIN(act, nvo) ? "PIN actualizado (oculto por seguridad).\n" : "No se pudo actualizar el PIN.\n");
    } else if (op == 7) {
        std::cout << "Codigo OTP temporal para retiro sin tarjeta: " << tar.generarOTP() << "\n";
    }
}

void Banco::subMenuSeguridadYSoporte(const std::shared_ptr<Cliente>& cli) {
    std::cout << "\n--- SEGURIDAD, ALERTAS Y SOPORTE ---\n";
    std::cout << "1. Configurar notificaciones\n";
    std::cout << "2. Gestionar dispositivos y sesiones\n";
    std::cout << "3. Radicar PQR / disputa\n";
    std::cout << "4. Solicitar cierre de cuenta\n";
    int op = leerEntero("Opcion: ", 1, 4);
    if (op == 1) {
        bool sms = (leerEntero("Alertas SMS (1 Si / 0 No): ", 0, 1) == 1);
        bool mail = (leerEntero("Alertas Email (1 Si / 0 No): ", 0, 1) == 1);
        bool push = (leerEntero("Alertas Push (1 Si / 0 No): ", 0, 1) == 1);
        double umb = leerDouble("Umbral de monto para alerta: $", 0.0);
        cli->configurarAlertas(sms, mail, push, umb);
        std::cout << "Alertas configuradas.\n";
    } else if (op == 2) {
        for (const auto& d : cli->getDispositivos()) {
            std::cout << d.id << " | " << d.nombre
                      << " | Activa: " << (d.activo ? "SI" : "NO")
                      << " | Biometria: " << (d.biometriaEnrolada ? "SI" : "NO") << "\n";
        }
        int sub = leerEntero("1. Cerrar sesion remota | 2. Enrolar biometria | 0. Volver: ", 0, 2);
        if (sub == 1) cli->cerrarSesionRemota(leerLinea("ID dispositivo: "));
        else if (sub == 2) cli->enrolarBiometria(leerLinea("ID dispositivo: "));
    } else if (op == 3) {
        std::string tipo = leerLinea("Tipo (Peticion/Queja/Reclamo/Disputa): ");
        std::string desc = leerLinea("Descripcion: ");
        pqrs.push_back({nextPqrId++, cli->getUsername(), tipo, desc, "ABIERTA", "", obtenerFechaActual()});
        std::cout << "PQR radicada exitosamente.\n";
    } else if (op == 4) {
        std::string num = leerLinea("Numero de cuenta a cerrar: ");
        auto cta = cli->buscarCuenta(num);
        if (!cta) {
            std::cout << "Cuenta no encontrada.\n";
            return;
        }
        if (cta->getSaldoContable() != 0.0) {
            std::cout << "No se puede cerrar: el saldo contable debe estar en cero ($0.00).\n";
            return;
        }
        cta->setEstado(EstadoCuenta::CERRADA);
        std::cout << "Cuenta CERRADA exitosamente.\n";
    }
}
