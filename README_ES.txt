DELTA MELODY ENGINE V1.0 — PROYECTO VST3
========================================

Qué incluye esta primera base:
- Proyecto C++ con JUCE y CMake.
- Sintetizador propio (oscilador sine + armónico).
- Generación procedural de patrones de 4 compases.
- Estilos: Trap, Drill, Reggaetón e Hip-Hop.
- Tonalidades: 12 notas cromáticas.
- Escalas: mayor, menor natural, menor armónica, pentatónica menor,
  dórica, frigia, lidia y tonos enteros.
- Control de BPM y densidad.
- Salida de audio y eventos MIDI desde el plugin.

IMPORTANTE:
Este ZIP contiene el CÓDIGO FUENTE del plugin, no un .VST3 ya compilado.
No puedo afirmar que esté instalado o probado en tu PC. Hay que compilarlo
en Windows con Visual Studio 2022 y JUCE.

REQUISITOS:
1. Windows 10 de 64 bits.
2. Visual Studio 2022 (Desktop development with C++).
3. CMake 3.22 o superior.
4. Conexión a internet durante la primera compilación (CMake descarga JUCE 8.0.6).

COMPILAR:
1. Instala Visual Studio 2022 y marca "Desarrollo para el escritorio con C++".
2. Instala CMake.
3. Extrae este ZIP en una carpeta, por ejemplo C:\DELTA_MELODY_ENGINE.
4. Abre "Developer PowerShell for VS 2022".
5. Ejecuta:

   cd C:\DELTA_MELODY_ENGINE
   cmake -B build -S . -A x64
   cmake --build build --config Release

6. Busca el VST3 generado dentro de:
   build\DELTA_MELODY_ENGINE_artefacts\Release\VST3\
   (la ruta exacta puede variar según la versión de CMake/JUCE).

INSTALAR:
Copia la carpeta "DELTA MELODY ENGINE.vst3" a:
C:\Program Files\Common Files\VST3

Después abre FL Studio 2026:
Options > Manage plugins > Find installed plugins.
Busca DELTA MELODY ENGINE en la lista de instrumentos.

NOTA SOBRE MIDI:
El plugin declara salida MIDI y también genera audio internamente. La forma de
recibir/grabar MIDI generado puede depender del ruteo y de la compatibilidad
de FL Studio con la salida MIDI de instrumentos VST3. Si FL no expone esa
salida directamente, se puede añadir un flujo alternativo de exportación MIDI
en una siguiente versión.

LIMITACIONES DE V1.0:
- Banco de sonidos inicial: un timbre synth básico, no una librería comercial.
- Ocho escalas iniciales; no literalmente todas las escalas existentes.
- La generación actual crea patrones algorítmicos de cuatro compases.
- Aún no incluye exportación WAV/MIDI desde botones, presets ni navegador
  de sonidos.
Estas funciones quedan previstas para las siguientes iteraciones.
