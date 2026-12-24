# Sistema Bancario por Consola (C++17 - POO)

Proyecto modular en C++17 desarrollado íntegramente por consola, aplicando encapsulamiento, constructores/destructores, herencia y composición.

## Estructura del proyecto

* `include/`: archivos de cabecera (`.hpp` / `.h`).
* `src/`: implementaciones de clases (`.cpp`).
* `main.cpp`: punto de entrada del programa.
* `README.md`: documentación, compilación y guion de demostración.

## Compilación y ejecución

### Linux / macOS (g++ con C++17)

```bash
g++ -std=c++17 -Iinclude main.cpp src/*.cpp -o sistema_bancario
./sistema_bancario
```

### Windows — Entorno recomendado: MSYS2 UCRT64 (MinGW-w64)

Durante las pruebas en Windows se verificó que el entorno más confiable para compilar y ejecutar es la consola **MSYS2 UCRT64** (con `g++` de `mingw-w64-ucrt-x86_64-gcc`):

1. Abrir **MSYS2 UCRT64** desde el menú de Windows.
2. Ir a la carpeta del proyecto (ajusta la ruta si está en otro equipo):

   ```bash
   cd /ruta/a/SistemaBancario
   ```
3. Compilar y ejecutar:

   ```bash
   g++ -std=c++17 -Iinclude main.cpp src/*.cpp -o sistema_bancario.exe
   ./sistema_bancario.exe
   ```

### Nota sobre PowerShell en Windows

Si se intenta compilar directamente desde **PowerShell** usando `src/*.cpp` o archivos de respuesta (`@sources.txt`), pueden aparecer fallos por expansión de comodines, manejo de argumentos o *splatting*. Si necesitas compilar desde PowerShell:

* Lista los archivos `.cpp` explícitamente, o
* Compila cada `.cpp` a objeto (`.o`) dentro de una carpeta temporal (por ejemplo `build/`) y luego enlaza el `.exe`, o
* Compila directamente dentro de **MSYS2 UCRT64** (recomendado).

Antes de comprimir la entrega, elimina carpetas y archivos temporales de compilación (`build/`, `*.o`, `sources.txt`, `build_err.txt`, `link_error.txt`).

## Credenciales semilla (Administrador)

* **Usuario:** `admin`
* **Contraseña:** `admin123`

## Guion mínimo de demostración

1. Iniciar sesión como **Administrador** (`admin` / `admin123`) y crear un trabajador.
2. Cerrar sesión, iniciar como **Trabajador**, crear un cliente y abrirle una cuenta de **ahorros** y una **corriente**.
3. Iniciar sesión como **Cliente**, consultar saldos y realizar una transferencia entre cuentas propias.
4. Registrar un destinatario y realizar una transferencia a terceros o interbancaria simulada.
5. Realizar un pago de servicio y exportar un extracto (`.txt` o `.csv`) o certificado (`.txt`).
6. Probar una función de ahorros (bolsillos o intereses) y una de corriente (cheque o sobregiro).
7. Gestionar la tarjeta débito (congelar/descongelar, PIN u OTP) y radicar una PQR.

