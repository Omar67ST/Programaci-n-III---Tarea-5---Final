# Motor de búsqueda para plataformas de streaming
Debido a que unos archivos son muy grandes descargarlo en este drive: https://drive.google.com/drive/folders/178E6tIkLV2W1U4KqoRygZ74wy51j3wcc?usp=sharing

CURSO: Programación III
---

## INTEGRANTES

| Nombre y apellido | Código |
|---|---|
| Alvaro Mallky Alagón Aguilar | 202520221 |
| Sebastian Falvy Mendoza | 202510469 |
| Omar Sotelo Cusi | 202510448 |
| Joaquim Alexander Carrión Diaz | 202510461 |
| Rodrigo Muñoz Dominguez | 202410784 |

---

## 1. Objetivo del proyecto

El proyecto tiene como objetivo desarrollar una plataforma de streaming capaz de administrar y realizar búsquedas eficientes de películas a partir de información almacenada en archivos CSV previamente limpiados.
La plataforma permitirá realizar búsquedas por palabras exactas, frases y subcadenas parciales, con el propósito de optimizar la búsqueda de información dentro de títulos y sinopsis de películas.

Para esta tarea, el sistema implementa la siguiente estructura de datos principal:

- **Suffix Trie**: Árbol de caracteres que almacena **todos los sufijos** de cada palabra. Permite buscar cualquier substring en O(m) donde m es la longitud de la búsqueda. Se usan **5 tries independientes**: uno para títulos, uno para sinopsis, y uno para cada tipo de etiqueta (género, director, reparto).

Ejemplo: para indexar la palabra `"barco"` se insertan los sufijos `"barco"`, `"arco"`, `"rco"`, `"co"`. Buscar `"bar"` sigue el camino `raíz→b→a→r` y devuelve las películas que contienen ese substring.

---

| Trie | Datos indexados | Tipo de búsqueda |
|---|---|---|
| `trieTitulos` | Palabras del título | Substring (sufijos completos) |
| `trieSinopsis` | Primeras 100 palabras del plot | Substring |
| `trieGeneros` | Valores de género | Substring |
| `trieDirectores` | Nombre del director | Substring |
| `trieReparto` | Nombres de actores | Substring |

---

Además se implementa un sistema de recomendación utilizando un enfoque de Content-Based Filtering, recomendando películas según similitudes en género, palabras clave, contenido de la sinopsis, e interacciones realizadas por el usuario mediante "Like". Asimismo, para determinar la relevancia de una película al momento de la búsqueda, el sistema asigna un puntaje acumulativo basado en los criterios ya mencionados.

## 2. Tecnologías Utilizadas

| Elemento | Tecnología |
|---|---|
| IDE utilizado | CLion |
| Lenguaje de programación | C++ 20 |
| Control de versiones | Git y GitHub |
| Librerías utilizadas | STL (Standard Template Library) |
| Formato de almacenamiento de datos | CSV |
| Paralelismo | `std::async` / `std::future` (C++ STL) |
| Paradigmas aplicados | POO · Programación Genérica · Programación Paralela |

---

## 3. Arquitectura

El sistema sigue una arquitectura modular orientada al procesamiento, almacenamiento y búsqueda eficiente de información de películas. El flujo inicia con la lectura de archivos CSV que contienen títulos, sinopsis y atributos como género, director y elenco. Posteriormente, los datos pasan por una etapa de limpieza y tokenización, donde se normalizan caracteres, se eliminan símbolos innecesarios y el texto se divide en palabras para optimizar las búsquedas. Una vez procesados los datos, el sistema construye dos estructuras principales: un Inverted Index, encargado de relacionar palabras completas con las películas donde aparecen para realizar búsquedas exactas, y un Suffix Trie, utilizado para búsquedas parciales o por subcadenas dentro de títulos y sinopsis.

Ambas estructuras son utilizadas por un motor de búsqueda híbrida que combina precisión y eficiencia. El Inverted Index permite filtrar rápidamente películas candidatas mediante coincidencias exactas, mientras que el Suffix Trie complementa el proceso verificando coincidencias parciales dentro de los resultados obtenidos. Finalmente, el sistema organiza las películas mediante un algoritmo de relevancia que prioriza coincidencias en títulos, sinopsis, tags e interacciones del usuario, mostrando como resultado las cinco películas más relevantes según la búsqueda realizada.

<img src="ReadmeResource/Arquitectura.png" width="500">

## 4. Explicación de algoritmos:

Inverted Index: Es una estructura de datos que relaciona palabras con las películas en las que aparecen. Su objetivo es optimizar búsquedas exactas dentro de títulos, sinopsis y tags, permitiendo acceder rápidamente a los documentos asociados a una palabra específica.

| En lugar de almacenar | El sistema almacena |
|---|---|
| película → palabras | palabra → películas |

a) Inserción: Durante la construcción del índice, el sistema tokeniza el texto de cada película y almacena cada palabra dentro de una tabla hash junto con su identificador.

<img src="ReadmeResource/InvertedIndex.png" width="500">

b) Búsqueda exacta: Cuando el usuario realiza una búsqueda exacta, el sistema consulta directamente el índice utilizando la palabra ingresada.

<img src="ReadmeResource/BusquedaExacta.png" width="500">

Por otro lado, la complejidad temporal de la inserción y búsqueda dentro del Inverted Index utilizan tablas hash (`unordered_map`), permitiendo tiempos de acceso promedio muy bajos.

| Operación | Complejidad |
|---|---|
| Inserción | O(1) |
| Búsqueda exacta | O(1) |

Suffix Trie: Es una estructura de árbol que almacena todos los sufijos posibles de un texto. Su función principal es permitir búsquedas parciales o por subcadenas dentro de palabras y frases. Gracias a esta estructura, el sistema puede encontrar coincidencias incluso cuando el usuario ingresa únicamente una parte de la palabra.

a) Inserción: Para construir el Suffix Trie, el sistema genera todos los sufijos posibles del texto e inserta cada uno carácter por carácter dentro del árbol.

<img src="ReadmeResource/SuffixTrie.png" width="500">

b) Búsqueda parcial: Cuando el usuario realiza una búsqueda parcial, el sistema recorre el árbol carácter por carácter verificando si el patrón existe dentro de los sufijos almacenados.

<img src="ReadmeResource/BusquedaParcial.png" width="500">

La complejidad temporal de la búsqueda parcial depende únicamente de la longitud del patrón buscado, ya que el recorrido del árbol se realiza carácter por carácter.

| Operación | Complejidad |
|---|---|
| Complejidad Construcción del Trie | O(n²) |
| Búsqueda parcial | O(m) |

> *Donde n representa la longitud total del texto y m representa la longitud del patrón buscado.*

Búsqueda Híbrida: La búsqueda híbrida combina el uso del Inverted Index y el Suffix Trie para mejorar la precisión del sistema. Por un lado, el Inverted Index se encarga de reducir el universo de búsqueda seleccionando únicamente las películas que contienen palabras clave exactas de la consulta. Luego, el Suffix Trie verifica si la frase o subcadena completa realmente aparece dentro del título o sinopsis, refinando así los resultados obtenidos.

<img src="ReadmeResource/BusquedaHibrida.png" width="500">

## 5. Sistema de recomendación:
El sistema de relevancia tiene como objetivo determinar qué películas son más importantes respecto a la búsqueda realizada por el usuario. Para ello, el sistema asigna un puntaje acumulativo según el tipo de coincidencia encontrada dentro de la información.

### Tabla de criterio de puntaje:

| Criterio | Puntaje |
|---|---|
| Coincidencia exacta en el título | +50 |
| Coincidencia parcial en el título | +40 |
| Coincidencia exacta en la sinopsis | +30 |
| Coincidencia parcial en la sinopsis | +20 |
| Coincidencia en género | +20 |
| Coincidencia en director o cast | +10 |
| Película marcada con "Like" por el usuario | +30 |

Una vez calculado el puntaje de relevancia de cada película, el sistema ordena los resultados de mayor a menor según la coincidencia obtenida. Posteriormente, se muestran las cinco películas más relevantes para la búsqueda realizada, permitiendo además visualizar resultados adicionales mediante un sistema de paginación.

## 6. Paradigmas de programación aplicados

### 6.1 Programación Orientada a Objetos (POO)

El sistema aplica los cuatro pilares de la POO:

- **Encapsulamiento**: `Movie`, `Plataforma`, `SearchEngine` exponen solo métodos públicos; el estado interno es privado.
- **Herencia**: `IRankingStrategy` es la clase base abstracta; `RankingRelevancia`, `RankingPopularidad` y `RankingFecha` la heredan e implementan.
- **Polimorfismo**: `Plataforma::rankear()` invoca `estrategiaRanking->rankear(...)` sin conocer la clase concreta (polimorfismo en tiempo de ejecución).
- **Abstracción**: `IObserver` e `IRankingStrategy` son interfaces puras que definen contratos sin implementación.

### 6.2 Programación Genérica

Se utiliza la STL de C++ de forma intensiva, cuyas clases son todas templates genéricos:

| Tipo genérico STL | Uso en el proyecto |
|---|---|
| `vector<T>` | Lista de películas, resultados, cast, géneros |
| `set<int>` | IDs de películas con Like y Watch Later (sin duplicados) |
| `unordered_map<K, V>` | Índice invertido (palabra → IDs), hijos del SuffixNode |
| `future<T>` | Retorno tipado de `std::async` en indexación paralela |

Además, `SuffixNode` usa `unordered_map<char, SuffixNode*>` como estructura genérica recursiva, y el sistema de ranking emplea `std::sort` con un comparador lambda genérico.

### 6.3 Programación Paralela

Explicada en detalle en la sección 9.

## 7. Clases y estructuras del programa:

### Movie
La clase `Movie` representa la información principal de cada película almacenada dentro del sistema. Contiene atributos correspondientes a los datos obtenidos desde el archivo CSV.

```cpp
class Movie {
private:
    int id;
    int releaseYear;
    string title;
    string originEthnicity;
    string director;
    vector<string> cast;
    vector<string> genres;
    string wikiPage;
    string plot;

public:
    int getId();
    string getTitle();
    string getPlot();
};
```
---


### CSVReader
La clase `CSVReader` tiene como función leer los archivos CSV y convertir cada fila en objetos de tipo `Movie`.

```cpp
class CSVReader {
public:
    vector<Movie> loadCSV(string filePath);
};
```
---

### DataCleaner
La clase `DataCleaner` se encarga de limpiar y normalizar los datos obtenidos desde el CSV, eliminando caracteres innecesarios, corrigiendo formatos y estandarizando el texto antes de construir las estructuras de búsqueda.

```cpp
class DataCleaner {
public:
    vector<Movie> cleanData(vector<Movie> movies);
};
```

---

### Tokenizer
La clase `Tokenizer` divide títulos y sinopsis en palabras individuales para facilitar la construcción del índice invertido y las búsquedas.

```cpp
class Tokenizer {
public:
    vector<string> tokenize(string text);
};
```

---

### InvertedIndex
La clase `InvertedIndex` almacena la relación entre palabras y películas. Permite realizar búsquedas exactas de manera eficiente mediante acceso rápido a los documentos asociados a cada palabra.

```cpp
class InvertedIndex {
private:
    unordered_map<string, vector<int>> index;

public:
    void insertWord(string word, int movieId);
    vector<int> searchWord(string word);
};
```

---

### SuffixNode
La estructura `SuffixNode` representa un nodo dentro del `Suffix Trie`. Cada nodo almacena conexiones hacia los siguientes caracteres posibles dentro de los sufijos del texto.

```cpp
struct SuffixNode {
    unordered_map<char, SuffixNode*> children;
    bool isEnd;
};
```

---

### SuffixTrie

La clase `SuffixTrie` administra la construcción y recorrido del Trie de sufijos. Su objetivo es permitir búsquedas parciales y coincidencias internas dentro de palabras y frases.

```cpp
class SuffixTrie {
private:
    SuffixNode* root;

public:
    void insertSuffix(string suffix);
    bool searchSubstring(string pattern);
};
```

---

### RankingSystem
La clase `RankingSystem` calcula la relevancia de las películas encontradas durante la búsqueda. El puntaje se obtiene según coincidencias en títulos, sinopsis, tags e interacciones del usuario.

```cpp
class RankingSystem {
public:
    vector<Movie> rankMovies(
        vector<Movie> movies,
        string query
    );
};
```

---

### RecommendationSystem
La clase `RecommendationSystem` implementa un sistema de recomendación basado en `Content-Based Filtering`, sugiriendo películas similares según género, palabras clave, contenido de la sinopsis e interacciones realizadas por el usuario.

```cpp
class RecommendationSystem {
public:
    vector<Movie> recommendMovies(
        vector<Movie> likedMovies,
        vector<Movie> allMovies
    );
};
```

---

### SearchEngine
La clase `SearchEngine` actúa como el motor principal de búsqueda del sistema. Se encarga de coordinar el uso del `Inverted Index` y el `Suffix Trie` para realizar búsquedas híbridas y devolver resultados relevantes al usuario.

```cpp
class SearchEngine {
private:
    InvertedIndex invertedIndex;
    unordered_map<int, SuffixTrie> suffixTries;
    RankingSystem rankingSystem;

public:
    vector<Movie> search(string query);
    vector<Movie> searchByTag(string tag);
};
```

## 8. Pseudocódigos del programa

---

### Limpieza de datos
Este proceso limpia la información obtenida desde los archivos CSV para garantizar búsquedas consistentes y evitar errores producidos por datos incompletos. Se enfoca en la eliminación de datos duplicados, el tratamiento de valores nulos y faltantes, la estandarización de formatos y la corrección de problemas de encoding.

```text
ALGORITMO LimpiarDatos

ENTRADA: archivoCSV
SALIDA: peliculasLimpias

INICIO

    Lectura del archivoCSV

    PARA CADA fila EN archivoCSV HACER

        Eliminar registros duplicados
        Reemplazar valores nulos o vacíos
        Convertir texto a minúsculas
        Eliminar caracteres especiales
        Corregir problemas de comillas y encoding
        Estandarizar formatos de texto
        Crear objeto Movie
        Agregar Movie a peliculasLimpias

    FIN PARA

    RETORNAR peliculasLimpias

FIN
```

---

### Tokenización
La tokenización divide el texto en palabras individuales que posteriormente serán utilizadas durante la construcción del índice y las búsquedas.

```text
ALGORITMO Tokenizar

ENTRADA: texto
SALIDA: listaPalabras

INICIO

    Eliminar signos de puntuación
    Separar texto por espacios
    Guardar palabras en listaPalabras

    RETORNAR listaPalabras

FIN
```

---

### Construcción del Inverted Index
Es una estructura que permite relacionar cada palabra con las películas donde aparece, optimizando las búsquedas exactas.

```text
ALGORITMO ConstruirIndiceInvertido

ENTRADA: palabras, indice, document_id
SALIDA: indiceActualizado

INICIO

    PARA CADA palabra EN palabras HACER

        SI palabra NO EXISTE EN indice ENTONCES
            indice[palabra] ← lista vacía
        FIN SI

        SI document_id NO EXISTE EN indice[palabra] ENTONCES
            insertar document_id EN indice[palabra]
        FIN SI

    FIN PARA

    RETORNAR indiceActualizado

FIN
```

---

### Construcción del Suffix Trie
Es un árbol que almacena sufijos de texto para permitir búsquedas parciales o coincidencias por subcadenas.

```text
ALGORITMO ConstruirSuffixTrie

ENTRADA: texto
SALIDA: trie

INICIO

    Crear trie vacío

    PARA i ← 0 HASTA longitud(texto)-1 HACER

        sufijo ← subcadena(texto, i)

        InsertarSufijo(
            trie.raiz,
            sufijo
        )

    FIN PARA

    RETORNAR trie

FIN
```

---

### Inserción de Sufijos
Este algoritmo inserta cada sufijo dentro del Suffix Trie recorriendo el árbol carácter por carácter desde el nodo padre hacia sus nodos hijos. Si un nodo hijo no existe, se crea uno nuevo, permitiendo almacenar todos los posibles sufijos del texto.

```text
ALGORITMO InsertarSufijo

ENTRADA: nodo, sufijo
SALIDA: trieActualizado

INICIO

    actual ← nodo

    PARA CADA caracter EN sufijo HACER

        SI caracter NO EXISTE EN actual.hijos ENTONCES
            actual.hijos[caracter] ← nuevo Nodo
        FIN SI

        actual ← actual.hijos[caracter]

    FIN PARA

    actual.fin ← VERDADERO

    RETORNAR trieActualizado

FIN
```

---

### Búsqueda Exacta
La búsqueda exacta utiliza el Inverted Index para localizar películas mediante palabras completas.

```text
ALGORITMO BuscarPalabra

ENTRADA: indice, palabra
SALIDA: resultados

INICIO

    SI palabra EXISTE EN indice ENTONCES
        RETORNAR indice[palabra]
    FIN SI

    RETORNAR vacío

FIN
```

---

### Búsqueda Parcial
La búsqueda parcial verifica coincidencias internas dentro de palabras o frases utilizando el Suffix Trie.

```text
ALGORITMO BuscarSubstring

ENTRADA: arbolesSufijos, patron
SALIDA: resultados

INICIO

    resultados ← lista vacía

    PARA CADA doc_id EN arbolesSufijos HACER

        arbol ← arbolesSufijos[doc_id]

        SI ExistePatron(
            arbol.raiz,
            patron
        ) ENTONCES
            insertar doc_id EN resultados
        FIN SI

    FIN PARA

    RETORNAR resultados

FIN
```

---

### Verificación de patrones
Este algoritmo recorre el Suffix Trie para comprobar si un patrón existe dentro del texto almacenado.

```text
ALGORITMO ExistePatron

ENTRADA: nodo, patron
SALIDA: booleano

INICIO

    actual ← nodo

    PARA CADA caracter EN patron HACER

        SI caracter NO EXISTE EN actual.hijos ENTONCES
            RETORNAR FALSO
        FIN SI

        actual ← actual.hijos[caracter]

    FIN PARA

    RETORNAR VERDADERO

FIN
```

---

### Búsqueda Híbrida
La búsqueda híbrida combina el Inverted Index y el Suffix Trie para mejorar la precisión durante búsquedas de palabras, frases y subcadenas dentro de títulos y sinopsis.

```text
ALGORITMO BuscarHibrida

ENTRADA: indice, arbolesSufijos, consulta
SALIDA: resultados

INICIO

    palabras ← Tokenizar(consulta)

    candidatos ← BuscarPalabra(
        indice,
        palabras[0]
    )

    resultados ← lista vacía

    PARA CADA doc_id EN candidatos HACER

        arbol ← arbolesSufijos[doc_id]

        SI ExistePatron(
            arbol.raiz,
            consulta
        ) ENTONCES
            insertar doc_id EN resultados
        FIN SI

    FIN PARA

    RETORNAR resultados

FIN
```

---

### Búsqueda por tags
Este algoritmo permite buscar películas mediante atributos como género, director o elenco.

```text
ALGORITMO BuscarPorTag

ENTRADA: indiceTags, tag
SALIDA: resultados

INICIO

    SI tag EXISTE EN indiceTags ENTONCES
        RETORNAR indiceTags[tag]
    FIN SI

    RETORNAR vacío

FIN
```

---

### Sistema de Relevancia
El sistema de relevancia calcula un puntaje para determinar qué películas son más importantes respecto a la búsqueda realizada.

```text
ALGORITMO CalcularRelevancia

ENTRADA: peliculas, consulta
SALIDA: ranking

INICIO

    PARA CADA pelicula EN peliculas HACER

        puntaje ← 0

        SI consulta COINCIDE EXACTAMENTE EN pelicula.title ENTONCES
            puntaje ← puntaje + 50
        SINO SI consulta COINCIDE PARCIALMENTE EN pelicula.title ENTONCES
            puntaje ← puntaje + 40
        FIN SI

        SI consulta COINCIDE EXACTAMENTE EN pelicula.plot ENTONCES
            puntaje ← puntaje + 30
        SINO SI consulta COINCIDE PARCIALMENTE EN pelicula.plot ENTONCES
            puntaje ← puntaje + 20
        FIN SI

        SI consulta COINCIDE EN pelicula.genero ENTONCES
            puntaje ← puntaje + 20
        FIN SI

        SI consulta COINCIDE EN pelicula.director O pelicula.cast ENTONCES
            puntaje ← puntaje + 10
        FIN SI

        SI pelicula TIENE LIKE DEL USUARIO ENTONCES
            puntaje ← puntaje + 30
        FIN SI

        Guardar puntaje de pelicula

    FIN PARA

    Ordenar peliculas por puntaje descendente

    RETORNAR primeras 5 peliculas

FIN
```

---

### Sistema de Recomendación
El sistema de recomendación utiliza Content-Based Filtering para sugerir películas similares según gustos e interacciones del usuario.

```text
ALGORITMO RecomendarPeliculas

ENTRADA: likesUsuario, peliculas
SALIDA: recomendaciones

INICIO

    recomendaciones ← lista vacía

    PARA CADA peliculaLike EN likesUsuario HACER

        PARA CADA pelicula EN peliculas HACER

            SI genero SIMILAR O
               palabrasClave SIMILARES O
               sinopsis SIMILAR ENTONCES

                agregar pelicula A recomendaciones

            FIN SI

        FIN PARA

    FIN PARA

    Ordenar recomendaciones por similitud

    RETORNAR recomendaciones

FIN
```

---

### Construcción General del Sistema
El sistema integra todas las estructuras necesarias para permitir búsquedas y recomendaciones eficientes.

```text
ALGORITMO ConstruirSistema

ENTRADA: likesUsuario, peliculas
SALIDA: recomendaciones

INICIO

    Crear indiceInvertido vacío
    Crear arbolesSufijos vacío

    PARA CADA pelicula EN peliculas HACER

        texto ← pelicula.title + pelicula.plot

        palabras ← Tokenizar(texto)

        ConstruirIndiceInvertido(
            indiceInvertido,
            palabras,
            pelicula.id
        )

        arbol ← ConstruirSuffixTrie(texto)

        arbolesSufijos[pelicula.id] ← arbol

    FIN PARA

FIN
```

---

## 9. Patrones de Diseño

El sistema implementa cuatro patrones de diseño de la GoF:

### Patrón 1: Singleton — `Plataforma`

Solo puede existir **una instancia** de la plataforma de streaming. El constructor es privado y el acceso se realiza mediante `getInstance()`.

```cpp
class Plataforma {
    static Plataforma* instancia;  // la unica instancia
    Plataforma() {}                // constructor privado
public:
    static Plataforma* getInstance() {
        if (instancia == nullptr) instancia = new Plataforma();
        return instancia;
    }
};

// Uso:
Plataforma* plat = Plataforma::getInstance();
plat->buscarGeneral("barco");
```

---

### Patrón 2: Strategy — `IRankingStrategy`

Define una **familia de algoritmos de ranking** intercambiables. El criterio de ordenamiento puede cambiarse en tiempo de ejecución sin modificar el motor de búsqueda.

```cpp
class IRankingStrategy {
public:
    virtual vector<int> rankear(const vector<int>& ids,
                                const vector<Movie>& peliculas,
                                const string& query) = 0;
};

class RankingRelevancia  : public IRankingStrategy { ... };
class RankingPopularidad : public IRankingStrategy { ... };
class RankingFecha       : public IRankingStrategy { ... };
```

| Estrategia | Criterio principal |
|---|---|
| `RankingRelevancia` | Coincidencia en título + likes + búsquedas previas |
| `RankingPopularidad` | Cantidad de likes |
| `RankingFecha` | Año de lanzamiento (más recientes primero) |

---

### Patrón 3: Observer — `IObserver / NotificadorLike`

Cuando el usuario da **Like** a una película, la `Plataforma` (sujeto) notifica automáticamente a todos los observadores registrados.

```cpp
class IObserver {
public:
    virtual void onLike(const Movie& pelicula) = 0;
};

// Observador concreto
class NotificadorLike : public IObserver {
public:
    void onLike(const Movie& pelicula) override {
        cout << "[Notificacion] Recomendaciones actualizadas." << endl;
    }
};

// Uso:
plataforma->agregarObserver(new NotificadorLike());
plataforma->darLike(id);  // dispara onLike() en todos los observers
```

---

### Patrón 4: Factory Method — `RankingFactory`

Centraliza la **creación de estrategias de ranking**. El cliente solo indica el tipo (número) sin conocer las clases concretas.

```cpp
class RankingFactory {
public:
    static IRankingStrategy* crear(int tipo) {
        switch (tipo) {
            case 1: return new RankingRelevancia();
            case 2: return new RankingPopularidad();
            case 3: return new RankingFecha();
        }
    }
};

// Uso:
plataforma->setEstrategia(RankingFactory::crear(2)); // cambia a popularidad
```

---

## 10. Programación Paralela

La indexación usa `std::async` para construir los **5 tries en paralelo**. Como cada hilo escribe en su propio trie (sin datos compartidos), no se necesitan mutexes.

```
[Hilo 1] trieTitulos    ─┐
[Hilo 2] trieSinopsis   ─┤
[Hilo 3] trieGeneros    ─┼──> todos en paralelo (std::async)
[Hilo 4] trieDirectores ─┤
[Hilo 5] trieReparto    ─┘
         └── sin race conditions (cada hilo tiene su propio trie)
```

La búsqueda también lanza `trieTitulos` y `trieSinopsis` en paralelo por cada palabra de la consulta.

```cpp
auto fT = async(launch::async, [&, palabra]() { return trieTitulos.buscar(palabra); });
auto fS = async(launch::async, [&, palabra]() { return trieSinopsis.buscar(palabra); });
set<int> enTitulos  = fT.get();
set<int> enSinopsis = fS.get();
```

### Tabla de rendimiento

Medición con el dataset completo (70,344 películas), medido con `std::chrono::high_resolution_clock`.

| Operación | Sin paralelismo (estimado) | Con paralelismo (`std::async`) | Speedup estimado |
|---|---|---|---|
| Indexación completa (5 tries) — ejecución 1 (disco frío) | ~210 s | 115.2 s | ~1.8x |
| Indexación completa (5 tries) — ejecución 2 | ~120 s | 41.9 s | ~2.9x |
| Indexación completa (5 tries) — ejecución 3 | ~120 s | 42.6 s | ~2.8x |

> - Los tiempos **con paralelismo** fueron medidos directamente por el programa con `std::chrono`.
> - Los tiempos **sin paralelismo** son estimados: con 5 tries secuenciales, el tiempo esperado es ~(tiempo_paralelo × número_de_tries / núcleos_activos).
> - La ejecución 1 es significativamente más lenta porque el sistema operativo no tenía el CSV en caché de disco. Las ejecuciones 2 y 3 (~42 s) representan el tiempo estable de indexación paralela.

---

## 11. Referencias bibliográficas

Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. (2022). *Introduction to algorithms* (4th ed.). MIT Press.

Gamma, E., Helm, R., Johnson, R., & Vlissides, J. (1995). *Design patterns: Elements of reusable object-oriented software*. Addison-Wesley Professional.

Manning, C. D., Raghavan, P., & Schütze, H. (2008). *Introduction to information retrieval*. Cambridge University Press. https://nlp.stanford.edu/IR-book/

Pase, J. (2021). *Wikipedia movie plots* [Conjunto de datos]. Kaggle. https://www.kaggle.com/datasets/jrobischon/wikipedia-movie-plots

Stroustrup, B. (2013). *The C++ programming language* (4th ed.). Addison-Wesley Professional.

Weiss, M. A. (2014). *Data structures and algorithm analysis in C++* (4th ed.). Pearson Education.
