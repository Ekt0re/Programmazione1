/*
=====================================================================
  PRONTUARIO C++  -  LISTE, ARRAY DINAMICI, STRUCT
  Per cercare velocemente: Ctrl+F e digita il codice, es. [2.4]
=====================================================================

INDICE
  [1] TIPI E BASE DELLE LISTE
      [1.1] struct nodo (lista semplice)
      [1.2] stampa_lista
      [1.3] lunghezza (lista terminata da NULL)
      [1.4] lunghezza_circolare
  [2] INSERIMENTO IN LISTA SEMPLICE
      [2.1] insert_node            (dopo un nodo dato)
      [2.2] insert_first_v1        (in testa, ritorna la nuova testa)
      [2.3] insert_first           (in testa, puntatore per riferimento)
      [2.4] insert_last            (in coda)
      [2.5] insert_order           (in lista ordinata crescente)
      [2.6] insert_at              (in posizione i)
  [3] RIMOZIONE
      [3.1] remove_after           (stacca il nodo dopo x)
      [3.2] search_remove          (rimuove la prima occorrenza di un valore)
      [3.3] remove_first           (rimuove la testa)
      [3.4] remove_all             (rimuove tutte le occorrenze)
      [3.5] delete_list            (dealloca tutta la lista)
  [4] ALTRE OPERAZIONI SU LISTE
      [4.1] rovescia               (inverte la lista)
      [4.2] cerca                  (ritorna il puntatore al nodo)
      [4.3] conta                  (occorrenze di un valore)
      [4.4] somma / massimo
      [4.5] ultimo / n_esimo
      [4.6] copia                  (copia profonda)
      [4.7] concatena
      [4.8] array_a_lista / lista_a_array
      [4.9] liste_uguali / is_ordinata
      [4.10] fondi                 (fusione di due liste ordinate)
      [4.11] elimina_duplicati     (lista ordinata)
      [4.12] ordina                (insertion sort)
      [4.13] versioni ricorsive    (lunghezza, somma, stampa inversa)
  [5] LISTE CIRCOLARI
      [5.1] insert_circ / stampa_circolare
  [6] LISTE DOPPIAMENTE CONCATENATE
      [6.1] struct dnodo
      [6.2] versione circolare: stacca_dc, rimuovi_dc, insert_dc
      [6.3] versione NULL-terminata: dinsert_first, dinsert_after,
            dremove, dstampa_avanti, dstampa_indietro
  [7] ARRAY DINAMICI
      [7.1] array dinamico di int
      [7.2] stringhe dinamiche
      [7.3] matrici dinamiche (crea / stampa / dealloca)
      [7.4] ridimensiona_array
  [8] STRUCT
      [8.1] struct annidate (Data, persona, studente)
      [8.2] inizializzazione di una struct
      [8.3] accesso ai campi (. e ->)
      [8.4] passaggio a funzioni (per valore / per riferimento)
      [8.5] array di struct e ricerca per campo
  [9] ESEMPI CON main (interattivi: input da tastiera)
      [9.1] inserimento da utente con insert_node
      [9.2] rimozione e deallocazione elemento per elemento
  [10] FILE DI TESTO (fstream)
      [10.1] conta_studenti_file   (conta i record)
      [10.2] carica_studenti       (doppia lettura + array x2)
      [10.3] aggiungi_studente_file (scrive in coda, ios::app)
      [10.4] salva_studenti        (riscrive tutto il file)
      [10.5] stampa_righe_file     (getline)
      [10.6] conta_carattere       (get, carattere per carattere)
  [11] ARRAY DINAMICO DI STRUCT E SCHEMI RICORRENTI
      [11.1] raddoppia             (raddoppia la capienza)
      [11.2] aggiungi_in_array     (inserisce e raddoppia)
      [11.3] schema accumulo per categoria + massimo
      [11.4] switch su un carattere (prezzo_per_tipo)
  [12] PROGRAMMA IN PIU' FILE (.h/.cc) E CHECKLIST ERRORI
      [12.1] struttura .h/.cc/main e comando di compilazione
      [12.2] checklist errori frequenti
  [13] SCHEMA DI MENU (do-while) FINO A "ESCI"
  [14] main di prova (non interattivo, per testare le funzioni)
=====================================================================
*/

#include <iostream>   // cin, cout, endl
#include <cstring>    // strlen, strcpy, strcmp
#include <cstdio>     // remove (cancella un file)
#include <fstream>    // ifstream, ofstream (file)
#include <iomanip>    // setw (limita i caratteri letti)
using namespace std;   // evita di scrivere std:: davanti a cin, cout, ...

// =====================================================================
// [1] TIPI E BASE DELLE LISTE
// =====================================================================

// ---------- [1.1] struct nodo: elemento di una lista semplice ----------
struct nodo {
    int dato;       // informazione contenuta nel nodo
    nodo* next;     // puntatore al nodo successivo (NULL se e' l'ultimo)
};

// ---------- [1.2] stampa_lista: stampa tutti i valori ----------
void stampa_lista(nodo* s) {            // s e' la testa (copia locale del puntatore)
    for (; s != NULL; s = s->next)      // scorro finche' non finisco la lista
        cout << s->dato << " ";         // stampo il valore del nodo corrente
    cout << endl;                       // vado a capo alla fine
}

// ---------- [1.3] lunghezza di una lista terminata da NULL ----------
int lunghezza(nodo* s) {
    int l = 0;                          // contatore dei nodi, parte da 0
    for (; s != NULL; s = s->next)      // finche' il nodo corrente esiste
        l++;                            // conto il nodo e passo al successivo
    return l;                           // se la lista e' vuota ritorna 0
}

// ---------- [1.4] lunghezza di una lista circolare ----------
// s = un qualunque nodo della lista circolare (NULL se vuota)
// (nei tuoi appunti x era il primo elemento: qui basta s, ci si ferma quando si torna a s)
int lunghezza_circolare(nodo* s) {
    int l = 0;                          // lista vuota: lunghezza 0
    if (s != NULL) {                    // se la lista non e' vuota
        l = 1;                          // conto subito il nodo s
        for (nodo* q = s->next; q != s; q = q->next)  // giro finche' non torno a s
            l++;                        // conto ogni nodo incontrato
    }
    return l;
}

// =====================================================================
// [2] INSERIMENTO IN LISTA SEMPLICE
// =====================================================================

// ---------- [2.1] insert_node: inserisce t DOPO x ----------
// Precondizione: x != NULL, t gia' allocato.
void insert_node(nodo* x, nodo* t) {
    t->next = x->next;                  // il successivo di t diventa il vecchio successivo di x
    x->next = t;                        // il successivo di x diventa t (ORDINE IMPORTANTE!)
}

// ---------- [2.2] insert_first_v1: inserimento in testa, ritorna la nuova testa ----------
// Uso: lista = insert_first_v1(lista, 5);
nodo* insert_first_v1(nodo* s, int v) {
    nodo* n = new nodo;                 // alloco il nuovo nodo
    n->dato = v;                        // memorizzo il valore
    n->next = s;                        // il nuovo nodo punta alla vecchia testa
    return n;                           // il nuovo nodo e' la nuova testa
}

// ---------- [2.3] insert_first: inserimento in testa, puntatore per riferimento ----------
// Uso: insert_first(lista, 5);   (modifica direttamente "lista")
void insert_first(nodo*& s, int v) {
    nodo* n = new nodo;                 // alloco il nuovo nodo
    n->dato = v;                        // memorizzo il valore
    n->next = s;                        // il nuovo nodo punta alla vecchia testa
    s = n;                              // aggiorno la testa della lista del chiamante
}

// ---------- [2.4] insert_last: inserimento in coda ----------
void insert_last(nodo*& p, int v) {
    nodo* r = new nodo;                 // creo il nuovo nodo
    r->dato = v;                        // memorizzo il valore
    r->next = NULL;                     // sara' l'ultimo, quindi next = NULL
    if (p != NULL) {                    // lista NON vuota: devo cercare l'ultimo nodo
        nodo* q = p;                    // parto dalla testa
        while (q->next != NULL)         // finche' q non e' l'ultimo nodo
            q = q->next;                // avanzo
        q->next = r;                    // collego il nuovo nodo in fondo
    }
    else {
        p = r;                          // lista vuota: il nuovo nodo e' la testa
    }
}

// ---------- [2.5] insert_order: inserimento in lista ordinata crescente ----------
void insert_order(nodo*& p, int v) {
    if (p == NULL || p->dato >= v) {    // lista vuota o v va prima della testa
        insert_first(p, v);             // allora e' un inserimento in testa
    }
    else {
        nodo* q = p;                    // q cerchiamo il nodo dopo cui inserire
        while (q->next != NULL && q->next->dato <= v)  // mi fermo prima del primo nodo maggiore di v
            q = q->next;                // avanzo
        nodo* r = new nodo;             // creo il nuovo nodo
        r->dato = v;                    // memorizzo il valore
        r->next = q->next;              // collego il nuovo nodo al resto della lista
        q->next = r;                    // collego il nodo q al nuovo nodo
    }
}

// ---------- [2.6] insert_at: inserimento in posizione pos (0 = testa) ----------  [NUOVO]
// Se pos supera la lunghezza, inserisce in coda.
void insert_at(nodo*& p, int pos, int v) {
    if (pos <= 0 || p == NULL) {        // posizione 0 (o lista vuota): inserimento in testa
        insert_first(p, v);
        return;                         // ho finito
    }
    nodo* q = p;                        // parto dalla testa
    for (int i = 0; i < pos - 1 && q->next != NULL; i++)  // mi porto sul nodo che precede la posizione
        q = q->next;                    // avanzo (mi fermo prima se la lista finisce)
    nodo* n = new nodo;                 // creo il nuovo nodo
    n->dato = v;                        // memorizzo il valore
    insert_node(q, n);                  // lo inserisco dopo q
}

// =====================================================================
// [3] RIMOZIONE
// =====================================================================

// ---------- [3.1] remove_after: stacca (senza deallocare) il nodo dopo x ----------
// Ritorna il nodo staccato: ricordati di fare delete se non ti serve piu'.
// Precondizione: x != NULL e x->next != NULL.
nodo* remove_after(nodo* x) {
    nodo* y = x->next;                  // y e' il nodo da rimuovere
    x->next = y->next;                  // x salta y e punta al nodo successivo
    y->next = NULL;                     // scollego y dal resto della lista
    return y;                           // restituisco il nodo staccato
}

// ---------- [3.2] search_remove: rimuove la PRIMA occorrenza di val e dealloca ----------
void search_remove(nodo*& p, int val) {
    if (p == NULL) return;              // lista vuota: niente da fare
    if (p->dato == val) {               // il valore e' nella testa
        nodo* r = p;                    // salvo il nodo da eliminare
        p = p->next;                    // la nuova testa e' il secondo nodo
        delete r;                       // dealloco il vecchio primo nodo
        return;
    }
    nodo* q = p;                        // q scorre la lista guardando sempre q->next
    while (q->next != NULL) {           // finche' esiste un nodo successivo
        if (q->next->dato == val) {     // il successivo e' quello da eliminare
            nodo* r = q->next;          // salvo il nodo da eliminare
            q->next = r->next;          // q salta il nodo r
            delete r;                   // dealloco r
            return;                     // rimuovo solo la prima occorrenza
        }
        q = q->next;                    // altrimenti avanzo
    }
}

// ---------- [3.3] remove_first: rimuove la testa e ritorna il valore ----------  [NUOVO]
// Precondizione: lista non vuota.
int remove_first(nodo*& p) {
    nodo* r = p;                        // salvo la vecchia testa
    int v = r->dato;                    // salvo il valore da restituire
    p = p->next;                        // la nuova testa e' il secondo nodo
    delete r;                           // dealloco la vecchia testa
    return v;                           // restituisco il valore rimosso
}

// ---------- [3.4] remove_all: rimuove TUTTE le occorrenze di val ----------  [NUOVO]
void remove_all(nodo*& p, int val) {
    while (p != NULL && p->dato == val) {   // elimino finche' la testa vale val
        nodo* r = p;                    // salvo la testa
        p = p->next;                    // sposto la testa avanti
        delete r;                       // dealloco il nodo
    }
    if (p == NULL) return;              // la lista e' diventata vuota
    nodo* q = p;                        // da qui in poi la testa non vale val
    while (q->next != NULL) {           // scorro guardando il successivo
        if (q->next->dato == val) {     // il successivo va eliminato
            nodo* r = q->next;          // salvo il nodo
            q->next = r->next;          // lo salto
            delete r;                   // lo dealloco (NON avanzo: controllo il nuovo successivo)
        }
        else {
            q = q->next;                // il successivo va tenuto: avanzo
        }
    }
}

// ---------- [3.5] delete_list: dealloca tutta la lista ----------  [NUOVO]
void delete_list(nodo*& p) {
    while (p != NULL) {                 // finche' c'e' un nodo
        nodo* t = p;                    // salvo il nodo corrente
        p = p->next;                    // avanzo PRIMA di deallocare
        delete t;                       // dealloco il nodo salvato
    }                                   // alla fine p == NULL (lista vuota)
}

// =====================================================================
// [4] ALTRE OPERAZIONI SU LISTE
// =====================================================================

// ---------- [4.1] rovescia: inverte la lista (ritorna la nuova testa) ----------
// Uso: lista = rovescia(lista);
nodo* rovescia(nodo* x) {
    nodo* t;                            // t ricorda il successivo prima di modificare i collegamenti
    nodo* y = x;                        // y e' il nodo che sto girando
    nodo* r = NULL;                     // r e' la parte gia' rovesciata (all'inizio vuota)
    while (y != NULL) {                 // finche' ho nodi da girare
        t = y->next;                    // salvo il successivo
        y->next = r;                    // inverto il collegamento: y punta indietro
        r = y;                          // y diventa la nuova testa della parte rovesciata
        y = t;                          // passo al nodo salvato
    }
    return r;                           // r e' la nuova testa
}

// ---------- [4.2] cerca: ritorna il puntatore al primo nodo con valore v (o NULL) ----------  [NUOVO]
nodo* cerca(nodo* s, int v) {
    for (; s != NULL; s = s->next)      // scorro la lista
        if (s->dato == v) return s;     // trovato: ritorno il nodo
    return NULL;                        // non trovato
}

// ---------- [4.3] conta: quante volte compare v ----------  [NUOVO]
int conta(nodo* s, int v) {
    int c = 0;                          // contatore delle occorrenze
    for (; s != NULL; s = s->next)      // scorro la lista
        if (s->dato == v) c++;          // incremento se il nodo vale v
    return c;
}

// ---------- [4.4] somma e massimo ----------  [NUOVO]
int somma(nodo* s) {
    int t = 0;                          // accumulatore
    for (; s != NULL; s = s->next)      // scorro la lista
        t += s->dato;                   // aggiungo il valore
    return t;                           // lista vuota: 0
}
// Precondizione: lista non vuota (altrimenti s->dato su NULL = errore)
int massimo(nodo* s) {
    int m = s->dato;                    // parto dal primo valore
    for (s = s->next; s != NULL; s = s->next)   // guardo i nodi restanti
        if (s->dato > m) m = s->dato;   // aggiorno il massimo
    return m;
}

// ---------- [4.5] ultimo e n_esimo ----------  [NUOVO]
// ultimo nodo della lista (NULL se lista vuota)
nodo* ultimo(nodo* s) {
    if (s == NULL) return NULL;         // lista vuota
    while (s->next != NULL)             // finche' non sono sull'ultimo
        s = s->next;                    // avanzo
    return s;
}
// nodo in posizione i (0 = primo), NULL se la lista e' piu' corta
nodo* n_esimo(nodo* s, int i) {
    for (; s != NULL && i > 0; i--)     // avanzo i volte (o fino a fine lista)
        s = s->next;
    return s;                           // NULL se i >= lunghezza
}

// ---------- [4.6] copia: copia profonda (nuovi nodi, stessi valori) ----------  [NUOVO]
nodo* copia(nodo* s) {
    nodo* head = NULL;                  // testa della nuova lista
    nodo* tail = NULL;                  // ultimo nodo della nuova lista (evita di cercarlo ogni volta)
    for (; s != NULL; s = s->next) {    // scorro la lista originale
        nodo* n = new nodo;             // nuovo nodo
        n->dato = s->dato;              // copio il valore
        n->next = NULL;                 // sara' l'ultimo
        if (head == NULL) head = n;     // primo nodo: e' la testa
        else tail->next = n;            // altrimenti lo attacco in coda
        tail = n;                       // aggiorno l'ultimo nodo
    }
    return head;
}

// ---------- [4.7] concatena: attacca la lista b in fondo ad a ----------  [NUOVO]
// ATTENZIONE: i nodi di b vengono condivisi, non copiati.
void concatena(nodo*& a, nodo* b) {
    if (a == NULL) a = b;               // a vuota: il risultato e' b
    else ultimo(a)->next = b;           // altrimenti l'ultimo di a punta alla testa di b
}

// ---------- [4.8] array_a_lista e lista_a_array ----------  [NUOVO]
nodo* array_a_lista(int a[], int n) {
    nodo* p = NULL;                     // lista vuota
    for (int i = n - 1; i >= 0; i--)    // scorro l'array dalla fine...
        insert_first(p, a[i]);          // ...inserendo in testa: la lista resta nello stesso ordine
    return p;
}
// ritorna un nuovo array dinamico (da liberare con delete[]); n = numero di elementi
int* lista_a_array(nodo* s, int& n) {
    n = lunghezza(s);                   // quanti elementi servono
    int* a = new int[n];                // alloco l'array
    for (int i = 0; i < n; i++, s = s->next)  // copio ogni valore avanzando nella lista
        a[i] = s->dato;
    return a;
}

// ---------- [4.9] liste_uguali e is_ordinata ----------  [NUOVO]
bool liste_uguali(nodo* a, nodo* b) {
    while (a != NULL && b != NULL) {    // finche' entrambe hanno nodi
        if (a->dato != b->dato) return false;  // valori diversi: non uguali
        a = a->next;                    // avanzo in a
        b = b->next;                    // avanzo in b
    }
    return a == NULL && b == NULL;      // uguali solo se finiscono insieme
}
bool is_ordinata(nodo* s) {             // true se crescente (anche non stretta)
    for (; s != NULL && s->next != NULL; s = s->next)   // confronto ogni nodo con il successivo
        if (s->dato > s->next->dato) return false;      // trovata una inversione
    return true;
}

// ---------- [4.10] fondi: fusione di due liste ORDINATE (riusa i nodi) ----------  [NUOVO]
// Dopo la chiamata a e b non vanno piu' usate: i loro nodi sono nella lista risultato.
nodo* fondi(nodo* a, nodo* b) {
    nodo* head = NULL;                  // testa del risultato
    nodo* tail = NULL;                  // ultimo nodo del risultato
    while (a != NULL && b != NULL) {    // finche' entrambe hanno nodi
        nodo* m;                        // m = nodo minore da spostare nel risultato
        if (a->dato <= b->dato) { m = a; a = a->next; }   // prendo da a
        else                    { m = b; b = b->next; }   // prendo da b
        m->next = NULL;                 // stacco m dal resto
        if (head == NULL) head = m;     // primo nodo del risultato
        else tail->next = m;            // altrimenti in coda
        tail = m;                       // aggiorno l'ultimo
    }
    nodo* resto = (a != NULL) ? a : b;  // la lista che non e' finita (gia' ordinata)
    if (head == NULL) head = resto;     // entrambe vuote o una sola non vuota
    else tail->next = resto;            // attacco il resto in fondo
    return head;
}

// ---------- [4.11] elimina_duplicati: da lista ORDINATA ----------  [NUOVO]
void elimina_duplicati(nodo* p) {
    for (nodo* q = p; q != NULL && q->next != NULL; ) {   // q guarda il suo successivo
        if (q->dato == q->next->dato) { // successivo uguale: e' un duplicato
            nodo* r = q->next;          // salvo il duplicato
            q->next = r->next;          // lo salto
            delete r;                   // lo dealloco (non avanzo q)
        }
        else q = q->next;               // diverso: avanzo
    }
}

// ---------- [4.12] ordina: insertion sort su lista (riusa i nodi) ----------  [NUOVO]
void ordina(nodo*& p) {
    nodo* ord = NULL;                   // lista ordinata, all'inizio vuota
    while (p != NULL) {                 // finche' ho nodi da sistemare
        nodo* t = p;                    // prendo la testa della lista originale
        p = p->next;                    // la tolgo dall'originale
        if (ord == NULL || t->dato < ord->dato) {   // va in testa alla lista ordinata
            t->next = ord;
            ord = t;
        }
        else {
            nodo* q = ord;              // cerco il punto di inserimento
            while (q->next != NULL && q->next->dato <= t->dato)
                q = q->next;
            t->next = q->next;          // inserisco t dopo q
            q->next = t;
        }
    }
    p = ord;                            // la lista ordinata diventa la lista del chiamante
}

// ---------- [4.13] versioni ricorsive ----------  [NUOVO]
// Schema: caso base (lista vuota) + chiamata ricorsiva sul resto (s->next)
int lunghezza_ric(nodo* s) {
    if (s == NULL) return 0;            // caso base: lista vuota
    return 1 + lunghezza_ric(s->next);  // 1 per il nodo corrente + il resto
}
int somma_ric(nodo* s) {
    if (s == NULL) return 0;            // caso base
    return s->dato + somma_ric(s->next);
}
void stampa_inversa_ric(nodo* s) {      // stampa dall'ultimo al primo
    if (s == NULL) return;              // caso base
    stampa_inversa_ric(s->next);        // PRIMA stampo il resto...
    cout << s->dato << " ";             // ...POI il nodo corrente (ordine inverso)
}

// =====================================================================
// [5] LISTE CIRCOLARI  (l'ultimo nodo punta al primo)
// =====================================================================

// ---------- [5.1] insert_circ e stampa_circolare ----------  [NUOVO]
void insert_circ(nodo*& s, int v) {     // inserisce v DOPO s
    nodo* n = new nodo;                 // nuovo nodo
    n->dato = v;                        // memorizzo il valore
    if (s == NULL) {                    // lista vuota
        n->next = n;                    // l'unico nodo punta a se stesso
        s = n;
    }
    else {
        n->next = s->next;              // n punta al successivo di s
        s->next = n;                    // s punta a n
    }
}
void stampa_circolare(nodo* s) {
    if (s == NULL) return;              // lista vuota
    nodo* q = s;                        // parto da s
    do {                                // do-while: devo stampare s almeno una volta
        cout << q->dato << " ";         // stampo il valore
        q = q->next;                    // avanzo
    } while (q != s);                   // mi fermo quando sono tornato a s
    cout << endl;
}

// =====================================================================
// [6] LISTE DOPPIAMENTE CONCATENATE
// =====================================================================

// ---------- [6.1] struct dnodo ----------
struct dnodo {
    int dato;       // informazione contenuta nel nodo
    dnodo* prev;    // puntatore al nodo precedente
    dnodo* next;    // puntatore al nodo successivo
};

// ---------- [6.2] versione CIRCOLARE (come nei tuoi appunti) ----------
// Queste versioni NON controllano NULL: funzionano solo se la lista e'
// circolare (ogni nodo ha prev e next validi), oppure se c'e' un nodo sentinella.

// modo 1: stacca il nodo t dalla lista senza deallocarlo, e lo ritorna
dnodo* stacca_dc(dnodo* t) {
    t->next->prev = t->prev;            // il successivo di t punta al precedente di t
    t->prev->next = t->next;            // il precedente di t punta al successivo di t
    t->next = t->prev = NULL;           // t non e' piu' collegato a nulla
    return t;                           // ritorno il nodo staccato
}
// modo 2: rimuove il nodo t e lo dealloca
void rimuovi_dc(dnodo* t) {
    t->next->prev = t->prev;            // aggiorno il successivo
    t->prev->next = t->next;            // aggiorno il precedente
    delete t;                           // dealloco il nodo
}
// inserisce il nodo t DOPO il nodo x
void insert_dc(dnodo* x, dnodo* t) {
    t->next = x->next;                  // t punta al successivo di x
    t->next->prev = t;                  // il successivo di x ora ha t come precedente
    t->prev = x;                        // t ha x come precedente
    x->next = t;                        // x ha t come successivo
}

// ---------- [6.3] versione NULL-TERMINATA (prev della testa e next della coda = NULL) ----------  [NUOVO]
// inserimento in testa
void dinsert_first(dnodo*& p, int v) {
    dnodo* n = new dnodo;               // nuovo nodo
    n->dato = v;                        // valore
    n->prev = NULL;                     // sara' la testa: nessun precedente
    n->next = p;                        // il successivo e' la vecchia testa
    if (p != NULL) p->prev = n;         // la vecchia testa (se esiste) ha n come precedente
    p = n;                              // aggiorno la testa
}
// inserisce t dopo x
void dinsert_after(dnodo* x, dnodo* t) {
    t->next = x->next;                  // t punta al successivo di x
    t->prev = x;                        // t ha x come precedente
    if (x->next != NULL) x->next->prev = t;   // se esiste un successivo, il suo prev diventa t
    x->next = t;                        // x ha t come successivo
}
// rimuove e dealloca il nodo t; p e' la testa (puo' cambiare)
void dremove(dnodo*& p, dnodo* t) {
    if (t->prev != NULL) t->prev->next = t->next;   // il precedente salta t
    else p = t->next;                   // t era la testa: la nuova testa e' il successivo
    if (t->next != NULL) t->next->prev = t->prev;   // il successivo punta al precedente di t
    delete t;                           // dealloco t
}
void dstampa_avanti(dnodo* s) {         // dalla testa alla coda
    for (; s != NULL; s = s->next) cout << s->dato << " ";
    cout << endl;
}
void dstampa_indietro(dnodo* s) {       // dalla coda alla testa
    if (s == NULL) return;              // lista vuota
    while (s->next != NULL) s = s->next;    // vado in fondo
    for (; s != NULL; s = s->prev) cout << s->dato << " ";   // torno indietro con prev
    cout << endl;
}

// =====================================================================
// [7] ARRAY DINAMICI
// =====================================================================

// ---------- [7.1] array dinamico di int ----------
void esempio_array_dinamico() {
    int n;                              // dimensione scelta a runtime
    cin >> n;                           // leggo la dimensione
    int* a = new int[n];                // alloco n interi nello heap
    for (int i = 0; i < n; i++) {       // riempio l'array
        cout << endl << i + 1 << ": ";  // stampo il numero d'ordine
        cin >> a[i];                    // leggo l'elemento i
    }
    delete[] a;                         // dealloco con delete[] (NON delete semplice)
}

// ---------- [7.2] stringhe dinamiche ----------
void esempio_stringhe() {
    char* sb = new char[20];            // buffer di 20 char (max 19 caratteri + '\0')
    char* sc;                           // puntatore per la copia
    cin.getline(sb, 20);                // leggo al massimo 19 caratteri (cin >> sb potrebbe sforare)
    sc = new char[strlen(sb) + 1];      // +1 per il terminatore '\0'
    strcpy(sc, sb);                     // copio il contenuto (anche il '\0')
    cout << sc << endl;                 // stampo la copia
    delete[] sb;                        // libero il buffer originale
    delete[] sc;                        // libero la copia
}

// ---------- [7.3] matrici dinamiche ----------
int** crea_matrice(int dim1, int dim2) {    // dim1 righe, dim2 colonne
    int** M = new int*[dim1];           // array di dim1 puntatori (uno per riga)
    for (int i = 0; i < dim1; i++)      // per ogni riga
        M[i] = new int[dim2];           // alloco la riga di dim2 interi
    return M;
}
void stampa_matrice(int** M, int dim1, int dim2) {
    for (int i = 0; i < dim1; i++) {    // per ogni riga
        for (int j = 0; j < dim2; j++)  // per ogni colonna
            cout << M[i][j] << " ";     // stampo l'elemento
        cout << endl;                   // a capo a fine riga
    }
}
void dealloca_matrice(int** M, int dim1) {
    for (int i = 0; i < dim1; i++)      // prima libero ogni riga...
        delete[] M[i];
    delete[] M;                         // ...poi l'array dei puntatori (ordine inverso all'allocazione)
}

// ---------- [7.4] ridimensiona_array ----------  [NUOVO]
// Crea un array di dimensione nuovo_n, copia gli elementi (quelli che entrano), libera il vecchio.
void ridimensiona_array(int*& a, int n, int nuovo_n) {
    int* b = new int[nuovo_n];          // nuovo array
    int m = (n < nuovo_n) ? n : nuovo_n;    // quanti elementi copiare: il minimo tra i due
    for (int i = 0; i < m; i++)         // copio
        b[i] = a[i];
    for (int i = m; i < nuovo_n; i++)   // gli elementi in piu' li inizializzo a 0
        b[i] = 0;
    delete[] a;                         // libero il vecchio array
    a = b;                              // il chiamante ora vede il nuovo array
}

// =====================================================================
// [8] STRUCT
// =====================================================================

// ---------- [8.1] struct annidate ----------
struct Data {
    int giorno, mese, anno;
};
struct persona {                        // contiene una struct (Data)
    char nome[25], cognome[25];
    char comune_nascita[25];
    Data data_nascita;                  // struct annidata
    enum { F, M } sesso;                // enum anonimo: i valori sono persona::F e persona::M
};
struct studente {                       // contiene una struct che contiene una struct
    persona generalita;
    char matricola[10];
    int anno_iscrizione;
};

// ---------- [8.4] passaggio di struct a funzioni ----------
void stampa_persona(persona p) {        // PER VALORE: viene fatta una copia (lenta se grande)
    cout << p.nome << " " << p.cognome << ", nato a " << p.comune_nascita
         << " il " << p.data_nascita.giorno << "/" << p.data_nascita.mese
         << "/" << p.data_nascita.anno << endl;
}
void stampa_persona1(const persona& p) {    // PER RIFERIMENTO const: nessuna copia, non modificabile
    cout << p.nome << " " << p.cognome << endl;
}

// ---------- [8.2] inizializzazione ----------
void esempio_init_struct() {
    persona x = {"Paolo", "Rossi", "Trento", {21, 10, 1980}, persona::M};
    //           nome     cognome  comune     Data annidata   sesso (in C++ serve persona::)
    stampa_persona(x);                  // copia
    stampa_persona1(x);                 // nessuna copia
}

// ---------- [8.3] accesso ai campi ----------
struct complesso { double re, im; };    // numero complesso (rinominato da "complex")
void esempio_accesso_campi() {
    complesso c;                        // variabile struct
    complesso* pc = &c;                 // puntatore alla struct
    c.re = 2.5;                         // operatore . : accesso tramite variabile
    pc->im = 3;                         // operatore -> : accesso tramite puntatore (equivale a (*pc).im)
    cout << c.re << " " << c.im << endl;
    swap(c.re, c.im);                   // scambio i due campi (std::swap)
    cout << c.re << " " << c.im << endl;
}

// ---------- [8.5] array di struct e ricerca per campo ----------  [NUOVO]
// ritorna l'indice dello studente con la matricola data, -1 se non c'e'
int cerca_matricola(studente v[], int n, const char* mat) {
    for (int i = 0; i < n; i++)         // scorro l'array
        if (strcmp(v[i].matricola, mat) == 0)   // strcmp ritorna 0 se le stringhe sono uguali (NON usare ==)
            return i;
    return -1;                          // non trovato
}

// =====================================================================
// [9] ESEMPI CON main (interattivi)
// =====================================================================

// ---------- [9.1] inserimento da utente con insert_node ----------
// Ogni nuovo nodo viene inserito DOPO il primo: l'ordine finale e' primo, ultimo inserito, ..., secondo inserito.
void esempio_inserimento_utente() {
    nodo* x = new nodo;                 // creo il primo elemento
    cout << "Inserire numero: ";        // chiedo il valore
    cin >> x->dato;                     // lo leggo direttamente nel nodo
    x->next = NULL;                     // per ora e' l'unico nodo
    for (int i = 0; i < 10; i++) {      // inserisco altri 10 elementi
        nodo* t = new nodo;             // nuovo nodo
        cout << "Inserire un numero: ";
        cin >> t->dato;                 // leggo il valore
        t->next = NULL;                 // inizializzo next (sara' sovrascritto da insert_node)
        insert_node(x, t);              // lo inserisco subito dopo x
    }
    for (nodo* s = x; s != NULL; s = s->next)   // scorro la lista
        cout << "valore = " << s->dato << endl;
    delete_list(x);                     // libero la memoria
}

// ---------- [9.2] rimozione e deallocazione elemento per elemento ----------
void esempio_rimozione() {
    nodo* x = new nodo;                 // creo il primo elemento
    cout << "Inserire numero: ";
    cin >> x->dato;
    x->next = NULL;
    for (int i = 0; i < 10; i++) {      // aggiungo 10 elementi dopo x
        nodo* t = new nodo;
        cout << "Inserire un numero: ";
        cin >> t->dato;
        t->next = NULL;
        insert_node(x, t);
    }
    for (int i = 0; i < 10; i++) {      // rimuovo i 10 nodi dopo x
        nodo* t = remove_after(x);      // stacco il nodo dopo x
        cout << "valore = " << t->dato << endl;   // lo uso (qui lo stampo)
        delete t;                       // dealloco il nodo staccato
    }
    delete x;                           // dealloco il nodo iniziale
}

// =====================================================================
// [10] FILE DI TESTO (fstream)
//      Formato degli esempi: una riga per studente ->  matricola nome cognome anno
//      Es.:  A123 Mario Rossi 2024
// =====================================================================
// PROMEMORIA
//  - ifstream = lettura da file, ofstream = scrittura su file: si usano come cin e cout.
//  - Uno stream si converte in bool: "while (in >> x)" e' vero finche' la lettura riesce.
//  - setw(N) vale SOLO per la prossima >> : va ripetuto davanti a ogni stringa letta.
//  - Per rileggere con lo stesso stream: in.clear(); in.seekg(0);  (oppure close() e open() di nuovo)

// ---------- [10.1] contare i record del file ----------  [NUOVO]
// Ritorna il numero di righe/record, oppure -1 se il file non si apre.
int conta_studenti_file(const char* nomefile) {
    ifstream in(nomefile);                      // apro il file in lettura
    if (!in.is_open()) return -1;               // apertura fallita: segnalo l'errore
    studente s;                                 // struct d'appoggio in cui leggo ogni record
    int n = 0;                                  // contatore dei record
    while (in >> setw(10) >> s.matricola        // leggo la matricola (max 9 caratteri)
              >> setw(25) >> s.generalita.nome  // nome (max 24 caratteri)
              >> setw(25) >> s.generalita.cognome   // cognome (max 24 caratteri)
              >> s.anno_iscrizione)             // anno (numero)
        n++;                                    // un record letto per intero = uno studente
    in.close();                                 // chiudo il file
    return n;
}

// ---------- [10.2] caricare il file in un array dinamico (doppia lettura) ----------  [NUOVO]
// n = studenti letti, dim = capienza dell'array (il doppio di n). Ritorna l'array (NULL se errore).
// Da liberare con delete[] nel chiamante.
studente* carica_studenti(const char* nomefile, int& n, int& dim) {
    n = conta_studenti_file(nomefile);          // 1a lettura: conto i record
    if (n < 0) return NULL;                     // file non apribile
    dim = 2 * n;                                // spazio per il doppio degli studenti
    if (dim == 0) dim = 2;                      // file vuoto: lascio comunque spazio per inserire
    studente* v = new studente[dim];            // alloco l'array di struct
    ifstream in(nomefile);                      // 2a lettura: riapro il file dall'inizio
    for (int i = 0; i < n; i++)                 // leggo esattamente n record
        in >> setw(10) >> v[i].matricola
           >> setw(25) >> v[i].generalita.nome
           >> setw(25) >> v[i].generalita.cognome
           >> v[i].anno_iscrizione;
    in.close();
    return v;
}

// ---------- [10.3] aggiungere un record IN CODA al file ----------  [NUOVO]
bool aggiungi_studente_file(const char* nomefile, const studente& s) {
    ofstream out(nomefile, ios::app);           // ios::app = scrivo in coda senza cancellare nulla
    if (!out.is_open()) return false;           // non riesco a scrivere
    out << s.matricola << " " << s.generalita.nome << " "
        << s.generalita.cognome << " " << s.anno_iscrizione << endl;   // stesso formato che si legge
    out.close();
    return true;
}

// ---------- [10.4] salvare tutto l'array su file (SOVRASCRIVE) ----------  [NUOVO]
bool salva_studenti(const char* nomefile, const studente* v, int n) {
    ofstream out(nomefile);                     // senza ios::app il file viene svuotato
    if (!out.is_open()) return false;
    for (int i = 0; i < n; i++)                 // una riga per studente
        out << v[i].matricola << " " << v[i].generalita.nome << " "
            << v[i].generalita.cognome << " " << v[i].anno_iscrizione << endl;
    out.close();
    return true;
}

// ---------- [10.5] leggere il file riga per riga (getline) ----------  [NUOVO]
void stampa_righe_file(const char* nomefile) {
    ifstream in(nomefile);
    if (!in.is_open()) return;
    char riga[200];                             // buffer per una riga intera (spazi compresi)
    while (in.getline(riga, 200))               // legge fino a '\n'; vero finche' ci sono righe
        cout << riga << endl;
    in.close();
}

// ---------- [10.6] leggere carattere per carattere (get) ----------  [NUOVO]
int conta_carattere(const char* nomefile, char c) {
    ifstream in(nomefile);
    if (!in.is_open()) return -1;
    int cont = 0;                               // quante volte compare c
    char ch;                                    // carattere letto
    while (in.get(ch))                          // get legge anche spazi e '\n'
        if (ch == c) cont++;
    in.close();
    return cont;
}

// =====================================================================
// [11] ARRAY DINAMICO DI STRUCT E SCHEMI RICORRENTI
// =====================================================================

// ---------- [11.1] raddoppia: raddoppia la capienza di un array di struct ----------  [NUOVO]
// Precondizione: tutti i dim elementi sono in uso.
// Per un altro tipo basta sostituire "studente" col tuo tipo.
void raddoppia(studente*& v, int& dim) {
    studente* b = new studente[dim * 2];        // nuovo array con capienza doppia
    for (int i = 0; i < dim; i++)               // copio tutti gli elementi
        b[i] = v[i];                            // (copia campo per campo della struct)
    delete[] v;                                 // libero il vecchio array
    v = b;                                      // il chiamante vede il nuovo array
    dim *= 2;                                   // aggiorno la capienza
}

// ---------- [11.2] aggiungi_in_array: inserisce e raddoppia se l'ultimo posto e' occupato ----------  [NUOVO]
// Precondizione: n < dim. n = elementi in uso (aumenta di 1), dim = capienza.
void aggiungi_in_array(studente*& v, int& n, int& dim, const studente& s) {
    v[n] = s;                                   // metto il nuovo elemento nel primo posto libero
    n++;                                        // un elemento in piu'
    if (n == dim)                               // l'ultimo posto e' stato occupato
        raddoppia(v, dim);                      // raddoppio, cosi' c'e' sempre un posto libero
}

// ---------- [11.3] SCHEMA: accumulo per categoria + categoria con valore massimo ----------  [NUOVO]
// Passi: 1) azzero l'array dei risultati  2) scorro i dati e accumulo nella categoria giusta
//        3) cerco l'indice del massimo  4) ritorno la categoria (nome/lettera) di quell'indice.
// Qui: conta studenti per sesso. r[0] = F, r[1] = M. Ritorna 'F' o 'M' (in parita' 'F').
char sesso_piu_numeroso(const studente* v, int n, int r[2]) {
    r[0] = r[1] = 0;                            // 1) azzero i contatori
    for (int i = 0; i < n; i++) {               // 2) scorro tutti gli studenti
        if (v[i].generalita.sesso == persona::F) r[0]++;
        else r[1]++;
    }
    return (r[0] >= r[1]) ? 'F' : 'M';          // 3-4) categoria col massimo
}

// ---------- [11.4] switch su un carattere (es. costo in base al tipo) ----------  [NUOVO]
// Ritorna -1 se il tipo non e' valido: il chiamante deve controllarlo.
double prezzo_per_tipo(char t) {
    switch (t) {                                // confronta t con ogni case
        case 'a': return 500;                   // stagionale (return esce dalla funzione: niente break)
        case 'm': return 150;                   // mensile
        case 's': return 50;                    // settimanale
        case 'g': return 10;                    // giornaliero
        default:  return -1;                    // qualunque altro carattere
    }
}

// =====================================================================
// [12] PROGRAMMA IN PIU' FILE (.h / .cc) E CHECKLIST
// =====================================================================
/*
[12.1] STRUTTURA CONSIGLIATA
  nome.h   -> dichiarazioni: costanti, struct, prototipi delle funzioni
              #ifndef NOME_H            // include guard: evita doppie inclusioni
              #define NOME_H
              const int LUN = 32;       // le const globali vanno bene nell'header
              struct Tipo { ... };      // i tipi vanno nell'header (servono sia a main che al .cc)
              bool Funzione(Tipo* a, int n);   // solo prototipi, niente corpi
              #endif
  nome.cc  -> implementazioni: #include <...>, #include "nome.h", using namespace std;
  main.cc  -> #include "nome.h"; contiene main (e le costanti che il testo chiede nel main)
  Compilazione:   g++ -Wall -Wextra main.cc nome.cc -o programma
  Esecuzione:     ./programma
  Regole:
   - Header utente con virgolette "nome.h", header di libreria con <...>.
   - NON scrivere "using namespace std;" nell'header.
   - NON definire variabili non const o corpi di funzione nell'header.
   - Se il testo dice "non definire altre funzioni", tutto il resto sta nel main.
   - Un array passato a funzione perde la dimensione: passa sempre anche n.
   - Parametri che la funzione non modifica: const (es. const Tipo* a).

[12.2] CHECKLIST ERRORI FREQUENTI
   [ ] stringhe: char[N+1] per N caratteri (spazio per '\0'); confronto con strcmp, mai con ==
   [ ] lettura di stringhe: cin >> setw(N) >> s  per non superare il buffer
   [ ] setw va ripetuto per ogni stringa
   [ ] dopo new[] ricordati delete[] (new -> delete, new[] -> delete[])
   [ ] file: controlla is_open() prima di leggere/scrivere
   [ ] scrittura in coda: ios::app; senza, il file viene svuotato
   [ ] dopo aver incrementato n, controlla se serve raddoppiare l'array
   [ ] nuovo dato non valido: non modificare ne' l'array ne' il file
   [ ] liste: in rimozione salva il nodo da cancellare PRIMA di scollegarlo
   [ ] liste: in inserimento ordine delle assegnazioni: prima t->next, poi x->next
   [ ] enum dentro struct: scrivere persona::M, non M
   [ ] confronti tra double: l'output di 500.0 e' "500", non "500.00" (cout)
*/

// =====================================================================
// [13] SCHEMA DI MENU RIPETUTO FINO A "ESCI"
// =====================================================================
void esempio_menu() {
    int scelta;                                 // opzione scelta dall'operatore
    do {                                        // do-while: il menu e' mostrato almeno una volta
        cout << "\n1) Operazione A\n2) Operazione B\n0) Esci\nScelta: ";
        cin >> scelta;                          // leggo la scelta
        if (scelta == 1) {
            cout << "eseguo A" << endl;         // qui la chiamata alla funzione A
        }
        else if (scelta == 2) {
            cout << "eseguo B" << endl;         // qui la chiamata alla funzione B
        }
        else if (scelta != 0) {                 // qualunque altro valore diverso da 0
            cout << "Scelta non valida" << endl;
        }
    } while (scelta != 0);                      // si ripete finche' non si sceglie 0
}

// =====================================================================
// [14] main DI PROVA (non interattivo)
// =====================================================================
int main() {
    int v[] = {5, 3, 8, 3, 1};          // dati di prova
    nodo* L = array_a_lista(v, 5);      // lista: 5 3 8 3 1
    cout << "lista:        "; stampa_lista(L);
    cout << "lunghezza:    " << lunghezza(L) << " (ric: " << lunghezza_ric(L) << ")" << endl;
    cout << "somma/max:    " << somma(L) << " / " << massimo(L) << endl;
    cout << "conta(3):     " << conta(L, 3) << endl;

    insert_last(L, 9);                  // in coda
    insert_first(L, 0);                 // in testa
    insert_at(L, 2, 77);                // in posizione 2
    cout << "dopo insert:  "; stampa_lista(L);

    remove_all(L, 3);                   // tolgo tutti i 3
    search_remove(L, 77);               // tolgo il 77
    cout << "dopo remove:  "; stampa_lista(L);

    L = rovescia(L);                    // inverto
    cout << "rovesciata:   "; stampa_lista(L);

    ordina(L);                          // ordino
    cout << "ordinata:     "; stampa_lista(L);
    cout << "is_ordinata:  " << is_ordinata(L) << endl;

    nodo* A = NULL; nodo* B = NULL;     // due liste ordinate da fondere
    insert_order(A, 4); insert_order(A, 1); insert_order(A, 6);
    insert_order(B, 2); insert_order(B, 5); insert_order(B, 6);
    nodo* F = fondi(A, B);              // A e B non vanno piu' usate
    cout << "fusione:      "; stampa_lista(F);
    elimina_duplicati(F);
    cout << "senza dupl.:  "; stampa_lista(F);
    cout << "stampa inv.:  "; stampa_inversa_ric(F); cout << endl;

    nodo* C = copia(F);                 // copia profonda
    cout << "uguali copia: " << liste_uguali(F, C) << endl;

    nodo* S = NULL;                     // lista circolare
    insert_circ(S, 1); insert_circ(S, 2); insert_circ(S, 3);
    cout << "circolare:    "; stampa_circolare(S);
    cout << "lung. circ.:  " << lunghezza_circolare(S) << endl;

    dnodo* D = NULL;                    // lista doppia NULL-terminata
    dinsert_first(D, 3); dinsert_first(D, 2); dinsert_first(D, 1);
    cout << "doppia avanti:   "; dstampa_avanti(D);
    cout << "doppia indietro: "; dstampa_indietro(D);
    dremove(D, D->next);                // rimuovo il secondo nodo
    cout << "dopo dremove:    "; dstampa_avanti(D);

    int** M = crea_matrice(2, 3);       // matrice 2x3
    for (int i = 0; i < 2; i++) for (int j = 0; j < 3; j++) M[i][j] = i * 3 + j;
    stampa_matrice(M, 2, 3);
    dealloca_matrice(M, 2);

    esempio_init_struct();
    esempio_accesso_campi();

    // ---- prova file + array di struct (usa un file temporaneo) ----
    const char* F_PROVA = "prova_studenti.txt"; // nome del file di prova
    {
        ofstream o(F_PROVA);                    // creo il file di prova (si chiude a fine blocco)
        o << "A1 Mario Rossi 2024\nA2 Anna Bianchi 2025\n";
    }
    int ns, dimS;                               // studenti presenti e capienza
    studente* VS = carica_studenti(F_PROVA, ns, dimS);
    cout << "studenti letti: " << ns << ", capienza: " << dimS << endl;
    for (int i = 0; i < ns; i++) VS[i].generalita.sesso = persona::F;   // il file non contiene il sesso: lo imposto a mano
    studente nuovo = {{"Luca", "Verdi", "Roma", {1, 1, 2000}, persona::M}, "A3", 2026};
    aggiungi_studente_file(F_PROVA, nuovo);     // lo scrivo in coda al file
    aggiungi_in_array(VS, ns, dimS, nuovo);     // lo metto nell'array
    aggiungi_in_array(VS, ns, dimS, nuovo);     // un altro: n arriva a dim e l'array raddoppia
    cout << "ora: " << ns << " studenti, capienza " << dimS << endl;
    int rs[2];
    cout << "sesso piu' numeroso: " << sesso_piu_numeroso(VS, ns, rs) << " (F=" << rs[0] << ", M=" << rs[1] << ")" << endl;
    cout << "righe del file:" << endl;
    stampa_righe_file(F_PROVA);
    cout << "caratteri 'a' nel file: " << conta_carattere(F_PROVA, 'a') << endl;
    cout << "prezzo tipo m: " << prezzo_per_tipo('m') << ", tipo x: " << prezzo_per_tipo('x') << endl;
    salva_studenti(F_PROVA, VS, ns);            // riscrivo il file con tutto l'array
    cout << "record nel file dopo salva: " << conta_studenti_file(F_PROVA) << endl;
    delete[] VS;                                // libero l'array
    remove(F_PROVA);                            // cancello il file di prova (funzione di <cstdio>)

    // pulizia della memoria
    delete_list(L); delete_list(F); delete_list(C);
    while (D != NULL) dremove(D, D);
    // (la lista circolare S va liberata a mano: qui e' una sola lista di 3 nodi)
    nodo* s1 = S->next; nodo* s2 = s1->next;
    delete s1; delete s2; delete S;

    // esempi interattivi: togli il commento per provarli
    // esempio_inserimento_utente();
    // esempio_rimozione();
    // esempio_array_dinamico();
    // esempio_stringhe();
    return 0;
}