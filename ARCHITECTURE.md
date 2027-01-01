# Reglas de Arquitectura y Generación de Código

## 1. Estructura de proyectos y carpetas
- **Core.Interfaces**: contratos/interfaces agnósticos al MCU (sin registros, SDK ni `#ifdef` de fabricante).
- **base_lpc845** (librería estática para LPC845):
  - `Firmware/`: soporte de bajo nivel de pines/IOCON (tablas, índices, helpers de registros de pin). **No** habilita clocks de `SYSCON`.
  - `Drivers/`: acceso directo a periféricos del MCU; cada driver gestiona su propio clock en `SYSCON`.
  - `Components/`: lógica de componentes/dispositivos y adaptadores sobre interfaces (ej. botones, debounce, refresco periódico).
- **Proyectos de aplicación**: ensamblado/wiring estático y `main`.

## 2. Namespaces y extensiones de archivo
- **Core.Interfaces**: namespace plano `Core::Interfaces` (sin sub-namespaces `Hal` / `Components`).
- **base_lpc845**: raíz `Lpc845` con sub-namespaces por carpeta:
  - `Lpc845::Firmware`
  - `Lpc845::Drivers`
  - `Lpc845::Components`
- **Extensiones**:
  - Todo código C++ nuevo con clases o plantillas: `.hpp` / `.cpp`.
  - `.h` reservado exclusivamente para código C o cabeceras C++ sin clases.

## 3. Convenciones de estilo y nombres
- Miembros privados de clases/structs: prefijo guion bajo al inicio (`_nombre`).
- Enums fuertemente tipados (`enum class`): siempre en `PascalCase` (y sus enumeradores también en `PascalCase`).
- Evitar typos en carpetas y símbolos (`Components`, `Lpc845`).
- Mantener coherencia con las firmas ya establecidas en el workspace.

## 4. Documentación (Doxygen)
- **Headers (`.h` / `.hpp`)**: obligatoria documentación Doxygen en clases, structs, enums, métodos públicos y parámetros/retornos relevantes.
- **Fuentes (`.cpp`)**: comentarios mínimos; reservarlos para algoritmos complejos, invariantes o trampas de hardware (p. ej. excepciones de `IOCON` en `PIO0_10`/`PIO0_11`/`PIO0_17`, orden de limpieza de flags).

## 5. Restricciones de sistemas embebidos
- Sin memoria dinámica (`new`, `delete`, `malloc`, `free`) en drivers ni componentes.
- Sin excepciones ni RTTI (`-fno-exceptions`, `-fno-rtti`).
- Reutilizar `LPC845Pin` y helpers existentes en `Firmware` antes de duplicar tablas o lógica de registros.
- ISRs cortas; callbacks con `void* context` cuando aplique y explicitación de seguridad ISR.
