#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <set>
#include <windows.h>
#include <conio.h>

#include "Plataforma.h"
#include "patterns/RankingFactory.h"
#include "patterns/Observer.h"

using namespace std;

// Caja visual con ancho fijo

static string rep(const string& c, int n) {
    string r; for (int i = 0; i < n; i++) r += c; return r;
}

// Cuenta caracteres visuales (tildes y ñ ocupan 2 bytes pero 1 columna en pantalla)
static int dispW(const string& s) {
    int w = 0;
    for (size_t i = 0; i < s.size(); ) {
        unsigned char c = (unsigned char)s[i];
        if      (c < 0x80) { w += 1; i += 1; }
        else if (c < 0xE0) { w += 1; i += 2; }
        else if (c < 0xF0) { w += 1; i += 3; }
        else               { w += 2; i += 4; } // emoji = 2 columnas
    }
    return w;
}

// Corta el string en n columnas visuales y agrega "..."
static string trunc(const string& s, int n) {
    if (dispW(s) <= n) return s;
    int w = 0;
    size_t i = 0;
    while (i < s.size()) {
        unsigned char c = (unsigned char)s[i];
        int    cw = (c < 0xF0) ? 1 : 2;
        size_t cb = (c < 0x80) ? 1 : (c < 0xE0) ? 2 : (c < 0xF0) ? 3 : 4;
        if (w + cw > n - 3) break;
        w += cw; i += cb;
    }
    return s.substr(0, i) + "...";
}

const int BW = 56; // repeticiones del caracter de borde horizontal
const int CW = 52; // ancho del contenido dentro de la caja

// Lineas de borde usando caracteres Unicode de caja doble (╔═╗) y simple (┌─┐)
const string MB_TOP = "  \xe2\x95\x94" + rep("\xe2\x95\x90", BW) + "\xe2\x95\x97";
const string MB_MID = "  \xe2\x95\xa0" + rep("\xe2\x95\x90", BW) + "\xe2\x95\xa3";
const string MB_BOT = "  \xe2\x95\x9a" + rep("\xe2\x95\x90", BW) + "\xe2\x95\x9d";
const string CB_TOP = "  \xe2\x94\x8c" + rep("\xe2\x94\x80", BW) + "\xe2\x94\x90";
const string CB_BOT = "  \xe2\x94\x94" + rep("\xe2\x94\x80", BW) + "\xe2\x94\x98";

// Fila de caja doble: rellena con espacios para que el borde derecho siempre quede alineado
string rM(const string& s) {
    string t = (dispW(s) > CW) ? trunc(s, CW) : s;
    int pad = CW - dispW(t);
    if (pad < 0) pad = 0;
    return "  \xe2\x95\x91  " + t + string(pad, ' ') + "  \xe2\x95\x91";
}

// Fila de caja simple: igual que rM pero con bordes de linea simple
string rC(const string& s) {
    string t = (dispW(s) > CW) ? trunc(s, CW) : s;
    int pad = CW - dispW(t);
    if (pad < 0) pad = 0;
    return "  \xe2\x94\x82  " + t + string(pad, ' ') + "  \xe2\x94\x82";
}

// Lectura de entrada sin eco

// Lee una sola tecla sin mostrarla; descarta el Enter residual del buffer
static char tecla() {
    int c = _getch();
    if (c == 0 || c == 0xE0) { _getch(); return '\0'; } // tecla especial (F1, flechas...)
    cout << '\n';
    while (_kbhit()) _getch(); // limpia Enter u otros bytes pendientes
    return (char)c;
}

// Lee una linea sin hacer eco propio; CLion ya muestra lo que el usuario escribe
static string leerLinea() {
    string result;
    int c;
    while ((c = _getch()) != '\r' && c != '\n') {
        if (c == 0 || c == 0xE0) { _getch(); continue; } // tecla especial, ignorar
        if (c == 8 || c == 127) { // backspace: elimina el ultimo caracter del buffer
            if (!result.empty()) {
                result.pop_back();
                while (!result.empty() && ((unsigned char)result.back() & 0xC0) == 0x80)
                    result.pop_back(); // retrocede bytes de continuation UTF-8
            }
            continue;
        }
        result += (char)c;
    }
    while (_kbhit()) _getch();
    return result;
}

// Utilidades generales

void pausar() { system("pause"); }

// Une un vector de strings con coma; limita a k elementos y agrega "..." si hay mas
string joinVec(const vector<string>& v, int k = 99) {
    string r;
    int lim = min((int)v.size(), k);
    for (int i = 0; i < lim; i++) { if (i) r += ", "; r += v[i]; }
    if ((int)v.size() > k) r += "...";
    return r;
}

// Tarjeta resumen de una pelicula

void mostrarCard(int num, const Movie& p) {
    string gen = joinVec(p.getGenres(), 2); // maximo 2 generos en la tarjeta
    if (gen.empty()) gen = "-";

    string numLabel = "[" + to_string(num) + "]  ";
    int titleW = CW - (int)numLabel.size(); // espacio restante para el titulo

    cout << CB_TOP << "\n";
    cout << rC(numLabel + trunc(p.getTitle(), titleW)) << "\n";
    cout << rC("Ano      : " + to_string(p.getReleaseYear())) << "\n";
    cout << rC("Director : " + trunc(p.getDirector(), CW - 11)) << "\n";
    cout << rC("Genero   : " + trunc(gen, CW - 11)) << "\n";
    cout << rC("Likes    : " + to_string(p.getLikes())) << "\n";
    cout << CB_BOT << "\n";
}

// Vista de detalle de una pelicula

void verDetalle(int id) {
    Plataforma* plat = Plataforma::getInstance();
    if (id < 0 || id >= plat->cantidadPeliculas()) return;

    Movie& p = plat->getPelicula(id);
    p.increaseSearchCount(); // registra que el usuario la consulto

    cout << "\n";
    cout << MB_TOP << "\n";
    cout << rM(trunc(p.getTitle() + " (" + to_string(p.getReleaseYear()) + ")", CW)) << "\n";
    cout << MB_MID << "\n";
    cout << rM("Director : " + trunc(p.getDirector(), CW - 11)) << "\n";

    string gen = joinVec(p.getGenres());
    cout << rM("Genero   : " + trunc(gen.empty() ? "-" : gen, CW - 11)) << "\n";

    string reparto = joinVec(p.getCast(), 4); // maximo 4 actores
    cout << rM("Reparto  : " + trunc(reparto.empty() ? "-" : reparto, CW - 11)) << "\n";

    cout << rM("Likes    : " + to_string(p.getLikes())) << "\n";
    cout << MB_MID << "\n";
    cout << rM("SINOPSIS:") << "\n";

    // Limita la sinopsis a 600 caracteres para no desbordar la pantalla
    string plot = p.getPlot();
    if ((int)plot.size() > 600) plot = plot.substr(0, 600) + "...";

    // Imprime la sinopsis cortando por palabras (word-wrap)
    size_t pos = 0;
    const int WP = CW - 2;
    while (pos < plot.size()) {
        size_t end = pos + WP;
        if (end >= plot.size()) { cout << rM("  " + plot.substr(pos)) << "\n"; break; }
        size_t sp = plot.rfind(' ', end); // busca el ultimo espacio antes del limite
        if (sp == string::npos || sp <= pos) sp = end;
        cout << rM("  " + plot.substr(pos, sp - pos)) << "\n";
        pos = sp + 1;
    }
    cout << MB_BOT << "\n";

    bool liked = plat->getLikedIds().count(id)   > 0;
    bool watch = plat->getWatchLater().count(id) > 0;

    cout << "\n";
    cout << "  \xe2\x9d\xa4  [1] Like" << (liked ? "  (ya likeada)" : "")
         << "     \xe2\x97\x89  [2] Ver mas tarde" << (watch ? "  (en lista)" : "")
         << "     [0] Volver\n";
    cout << "  Opcion: ";

    char c = tecla();
    int op = (c >= '0' && c <= '9') ? (c - '0') : -1;

    if (op == 1) {
        cout << (plat->darLike(id) ? "\n  Like registrado.\n" : "\n  Ya habia dado like.\n");
        pausar();
    } else if (op == 2) {
        cout << (plat->agregarWatchLater(id)
                    ? "\n  Agregada a Ver mas tarde.\n"
                    : "\n  Ya esta en tu lista.\n");
        pausar();
    }
}

// Lista paginada (5 resultados por pagina)

void mostrarPaginado(const vector<int>& ids, const string& titulo) {
    Plataforma* plat = Plataforma::getInstance();

    // Descarta filas corruptas del CSV: ano=0 o titulo vacio/fragmento de sinopsis
    vector<int> validos;
    for (int id : ids) {
        const Movie& m = plat->getPelicula(id);
        if (m.getReleaseYear() > 0
            && !m.getTitle().empty()
            && m.getTitle()[0] != ' ')
            validos.push_back(id);
    }

    if (validos.empty()) {
        cout << "\n  No se encontraron resultados.\n";
        pausar(); return;
    }

    const int PAG = 5;
    int total  = (int)validos.size();
    int inicio = 0;

    while (true) {
        int pagActual = inicio / PAG + 1;
        int pagTotal  = (total + PAG - 1) / PAG; // redondeo hacia arriba

        cout << "\n";
        cout << MB_TOP << "\n";
        cout << rM(trunc(titulo, CW)) << "\n";
        cout << rM("Pagina " + to_string(pagActual) + " de " + to_string(pagTotal) +
                   "   |   " + to_string(total) + " resultado(s)") << "\n";
        cout << MB_BOT << "\n\n";

        int hasta = min(inicio + PAG, total);
        for (int i = inicio; i < hasta; i++)
            mostrarCard(i - inicio + 1, plat->getPelicula(validos[i]));

        cout << "\n  ";
        if (inicio + PAG < total) cout << "[N] Siguiente   ";
        if (inicio > 0)           cout << "[P] Anterior    ";
        cout << "[1-5] Detalle   [0] Volver\n  Opcion: ";

        char input = tecla();

        if      (input == '0')                     break;
        else if (input == 'N' || input == 'n') { if (inicio + PAG < total) inicio += PAG; }
        else if (input == 'P' || input == 'p') { if (inicio > 0) inicio -= PAG; }
        else if (input >= '1' && input <= '5') {
            int idx = inicio + (input - '1');
            if (idx < total) verDetalle(validos[idx]);
        }
    }
}

// Funciones de cada opcion del menu

void buscarPorTexto() {
    cout << "\n  Buscar (titulo o sinopsis): ";
    string q = leerLinea();
    if (q.empty()) return;
    Plataforma* plat = Plataforma::getInstance();
    vector<int> ids  = plat->buscarGeneral(q);  // busca en todos los tries
    vector<int> rank = plat->rankear(ids, q);   // ordena por relevancia
    mostrarPaginado(rank, "Resultados: \"" + q + "\"");
}

void buscarPorTag() {
    cout << "\n";
    cout << MB_TOP << "\n";
    cout << rM("BUSCAR POR TAG") << "\n";
    cout << MB_MID << "\n";
    cout << rM("1. Genero    2. Director    3. Actor    0. Volver") << "\n";
    cout << MB_BOT << "\n";
    cout << "  Opcion: ";

    char c = tecla();
    int op = (c >= '0' && c <= '9') ? (c - '0') : -1;
    if (op == 0 || op == -1) return;

    string tipo, label;
    if      (op == 1) { tipo = "genero";   label = "Genero"; }
    else if (op == 2) { tipo = "director"; label = "Director"; }
    else if (op == 3) { tipo = "reparto";  label = "Actor"; }
    else return;

    cout << "  " << label << ": ";
    string val = leerLinea();
    if (val.empty()) return;

    Plataforma* plat = Plataforma::getInstance();
    vector<int> ids  = plat->buscarPorTag(tipo, val);
    vector<int> rank = plat->rankear(ids, val);
    mostrarPaginado(rank, label + ": \"" + val + "\"");
}

void mostrarWatchLater() {
    Plataforma* plat = Plataforma::getInstance();
    if (plat->getWatchLater().empty()) {
        cout << "\n  Tu lista de Ver mas tarde esta vacia.\n";
        pausar(); return;
    }
    vector<int> lista(plat->getWatchLater().begin(), plat->getWatchLater().end());
    mostrarPaginado(lista, "Ver mas tarde");
}

void mostrarRecomendaciones() {
    Plataforma* plat = Plataforma::getInstance();
    if (plat->getLikedIds().empty()) {
        cout << "\n  Da Like a peliculas para recibir recomendaciones.\n";
        pausar(); return;
    }
    mostrarPaginado(plat->getRecomendaciones(), "Recomendadas para ti");
}

void cambiarRanking() {
    Plataforma* plat = Plataforma::getInstance();
    cout << "\n";
    cout << MB_TOP << "\n";
    cout << rM("CRITERIO DE RANKING") << "\n";
    cout << MB_MID << "\n";
    cout << rM("Actual: " + trunc(plat->nombreEstrategia(), CW - 8)) << "\n";
    cout << MB_MID << "\n";
    cout << rM("1. Por relevancia (titulo + likes)") << "\n";
    cout << rM("2. Por popularidad (mas likes)") << "\n";
    cout << rM("3. Por fecha (mas recientes)") << "\n";
    cout << rM("0. Cancelar") << "\n";
    cout << MB_BOT << "\n";
    cout << "  Opcion: ";

    char c = tecla();
    int op = (c >= '0' && c <= '9') ? (c - '0') : -1;
    if (op >= 1 && op <= 3) {
        plat->setEstrategia(RankingFactory::crear(op)); // Factory crea la estrategia
        cout << "\n  Ranking cambiado a: " << plat->nombreEstrategia() << "\n";
        pausar();
    }
}

// Banner de "Continua viendo" al inicio del menu

void pantallaInicio() {
    Plataforma* plat = Plataforma::getInstance();
    const set<int>& wl = plat->getWatchLater();
    if (wl.empty()) return; // no mostrar si la lista esta vacia

    cout << "\n";
    cout << MB_TOP << "\n";
    cout << rM("CONTINUA VIENDO  (" + to_string(wl.size()) + " pelicula(s))") << "\n";
    cout << MB_MID << "\n";
    for (int id : wl) {
        Movie& p = plat->getPelicula(id);
        cout << rM("  > " + trunc(p.getTitle() + "  (" + to_string(p.getReleaseYear()) + ")", CW - 4)) << "\n";
    }
    cout << MB_BOT << "\n";
}

// Menu principal

void mostrarMenu() {
    Plataforma* plat = Plataforma::getInstance();
    pantallaInicio(); // muestra "Continua viendo" si hay peliculas guardadas

    const set<int>& wl    = plat->getWatchLater();
    const set<int>& liked = plat->getLikedIds();

    // Opciones dinamicas: muestran contador si hay items
    string opt3 = "3. Ver mas tarde";
    if (!wl.empty()) opt3 += "  (" + to_string(wl.size()) + " pelicula(s))";

    string opt4 = "4. Mis recomendaciones";
    if (!liked.empty()) opt4 += "  (" + to_string(liked.size()) + " like(s))";

    cout << "\n";
    cout << MB_TOP << "\n";
    cout << rM("           PLATAFORMA DE STREAMING") << "\n";
    cout << MB_MID << "\n";
    cout << rM("Ranking: " + trunc(plat->nombreEstrategia(), CW - 9)) << "\n";
    cout << MB_MID << "\n";
    cout << rM("1. Buscar pelicula (titulo o sinopsis)") << "\n";
    cout << rM("2. Buscar por tag  (genero, director, actor)") << "\n";
    cout << rM(opt3) << "\n";
    cout << rM(opt4) << "\n";
    cout << rM("5. Cambiar criterio de ranking") << "\n";
    cout << rM("0. Salir") << "\n";
    cout << MB_BOT << "\n";
    cout << "  Opcion: ";
}

// Punto de entrada del programa

int main() {
    SetConsoleOutputCP(CP_UTF8); // habilita UTF-8 en la salida de la consola
    SetConsoleCP(CP_UTF8);       // habilita UTF-8 en la entrada

    Plataforma* plat = Plataforma::getInstance(); // instancia unica (Singleton)
    NotificadorLike notificador;
    plat->agregarObserver(&notificador); // registra observer para eventos de Like

    cout << "\n  Cargando base de datos...\n";
    bool ok = plat->cargarCSV("dataCleaner.csv");
    if (!ok) ok = plat->cargarCSV("wiki_movie_plots_deduped.csv"); // fallback al CSV original
    if (!ok) {
        cerr << "\n  Error: no se encontro el archivo CSV.\n"
             << "  Coloca 'wiki_movie_plots_deduped.csv' junto al ejecutable.\n";
        pausar();
        return 1;
    }

    cout << "\n  " << plat->cantidadPeliculas() << " peliculas cargadas.\n\n";
    pausar(); // el menu aparece despues de presionar una tecla

    int opcion = -1;
    do {
        mostrarMenu();
        char c = tecla();
        opcion = (c >= '0' && c <= '9') ? (c - '0') : -1;

        switch (opcion) {
            case 1: buscarPorTexto();         break;
            case 2: buscarPorTag();           break;
            case 3: mostrarWatchLater();      break;
            case 4: mostrarRecomendaciones(); break;
            case 5: cambiarRanking();         break;
            case 0: cout << "\n  Hasta luego!\n\n"; break;
            default:
                cout << "\n  Opcion invalida.\n";
                pausar();
        }
    } while (opcion != 0);

    return 0;
}
