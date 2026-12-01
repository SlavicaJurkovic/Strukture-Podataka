#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Artikl* PositionArt;

typedef struct Artikl {
    char naziv[50];
    int kolicina;
    double cijena;
    PositionArt next;
} Artikl;

typedef struct Racun* Position;

typedef struct Racun {
    char datum[11];
    PositionArt artiklNext;
    Position next;
} Racun;

int insertArtikl(PositionArt head, char* naziv, int kolicina, double cijena);
int insertRacun(Position head, char* datum, PositionArt artikli);
int ucitajRacun(char* ime, Position head);
int readFile(Position head);
int ispisRacuna(Position head);
int upit(Position head, char* naziv, char* datumOd, char* datumDo);
int BrisiSveArtikle(PositionArt head);
int BrisiSveRacune(Position head);

int main() {

    Racun Head = {
        .datum = { 0 },
        .artiklNext = NULL,
        .next = NULL
    };

    Position p = &Head;

    char naziv[50];
    char datumOd[11];
    char datumDo[11];
    
    if (!readFile(p)) {
        printf("Greska pri ucitavanju datoteka.\n");
        BrisiSveRacune(p);
        return 1;
    }

    printf("Ucitani racuni:\n");
    ispisRacuna(p);

    printf("\nUnesite naziv artikla:\n");
    scanf("%s",naziv);

    printf("Unesite pocetni datum (YYYY-MM-DD):\n");
    scanf("%s",datumOd);

    printf("Unesite zavrsni datum (YYYY-MM-DD):\n");
    scanf("%s",datumDo);

    if (strcmp(datumOd,datumDo) > 0) {
        printf("Pocetni datum ne smije biti nakon zavrsnog datuma.\n");
    }
    else {
        upit(p,naziv,datumOd,datumDo);
    }

    BrisiSveRacune(p);

    return 0;
}

int insertArtikl(PositionArt head, char* naziv, int kolicina, double cijena) {

    PositionArt newArtikl = NULL;

    while (head->next != NULL && strcmp(head->next->naziv, naziv) < 0)
        head = head->next;

    newArtikl = (PositionArt)malloc(sizeof(Artikl));

    if (newArtikl == NULL)
        return 0;

    strcpy(newArtikl->naziv, naziv);
    newArtikl->kolicina = kolicina;
    newArtikl->cijena = cijena;

    newArtikl->next = head->next;
    head->next = newArtikl;

    return 1;
}

int insertRacun(Position head, char* datum, PositionArt artikli) {

    Position newRacun = NULL;

    while (head->next != NULL && strcmp(head->next->datum, datum) < 0)
        head = head->next;

    newRacun = (Position)malloc(sizeof(Racun));

    if (newRacun == NULL)
        return 0;

    strcpy(newRacun->datum, datum);
    newRacun->artiklNext = artikli;

    newRacun->next = head->next;
    head->next = newRacun;

    return 1;
}

int ucitajRacun(char* ime, Position head) {

    FILE* fp;
    char datum[11];
    char naziv[50];
    int kolicina;
    double cijena;
    int rezultat;

    Artikl HeadArt = {
        .naziv = { 0 },
        .kolicina = 0,
        .cijena = 0,
        .next = NULL
    };

    PositionArt artikli = &HeadArt;

    fp = fopen(ime, "r");

    if (fp == NULL)
        return 0;

    if (fscanf(fp, "%s", datum) != 1) {
        fclose(fp);
        return 0;
    }

    while ((rezultat = fscanf(fp, "%s %d %lf", naziv, &kolicina, &cijena)) == 3) {

        if (!insertArtikl(artikli, naziv, kolicina, cijena)) {
            fclose(fp);
            BrisiSveArtikle(artikli);
            return 0;
        }
    }

    if (rezultat != EOF) {
        fclose(fp);
        BrisiSveArtikle(artikli);
        return 0;
    }

    fclose(fp);

    if (!insertRacun(head, datum, artikli->next)) {
        BrisiSveArtikle(artikli);
        return 0;
    }

    return 1;
}

int readFile(Position head) {

    FILE* fp;
    char nazivDatoteke[100];

    fp = fopen("racuni.txt", "r");

    if (fp == NULL)
        return 0;

    while (fscanf(fp, "%s", nazivDatoteke) == 1) {

        if (!ucitajRacun(nazivDatoteke, head)) {
            fclose(fp);
            return 0;
        }
    }

    fclose(fp);

    return 1;
}

int ispisRacuna(Position head) {

    Position temp = head->next;
    PositionArt artikl;

    if (temp == NULL) {
        printf("Lista racuna je prazna.\n");
        return 0;
    }

    while (temp != NULL) {

        printf("\nDatum: %s\n", temp->datum);

        artikl = temp->artiklNext;

        while (artikl != NULL) {
            printf("%s %d %.2f\n",
                artikl->naziv,
                artikl->kolicina,
                artikl->cijena);

            artikl = artikl->next;
        }

        temp = temp->next;
    }

    return 1;
}

int upit(Position head, char* naziv, char* datumOd, char* datumDo) {

    Position temp = head->next;
    PositionArt artikl;

    int ukupnaKolicina = 0;
    double ukupnoNovaca = 0;

    while (temp != NULL) {

        if (strcmp(temp->datum, datumOd) >= 0 && strcmp(temp->datum, datumDo) <= 0) {

            artikl = temp->artiklNext;

            while (artikl != NULL) {

                if (strcmp(artikl->naziv, naziv) == 0) {
                    ukupnaKolicina += artikl->kolicina;
                    ukupnoNovaca += artikl->kolicina * artikl->cijena;
                }

                artikl = artikl->next;
            }
        }

        temp = temp->next;
    }

    printf("\nRezultat upita za artikl %s:\n", naziv);
    printf("Ukupna kolicina: %d\n", ukupnaKolicina);
    printf("Ukupno potroseno: %.2f\n", ukupnoNovaca);

    return 1;
}

int BrisiSveArtikle(PositionArt head) {

    PositionArt temp = NULL;

    while (head->next != NULL) {
        temp = head->next;
        head->next = temp->next;
        free(temp);
    }

    return 1;
}

int BrisiSveRacune(Position head) {

    Position temp = NULL;

    while (head->next != NULL) {

        temp = head->next;
        head->next = temp->next;

        Artikl HeadArt = {
            .naziv = { 0 },
            .kolicina = 0,
            .cijena = 0,
            .next = temp->artiklNext
        };

        BrisiSveArtikle(&HeadArt);

        free(temp);
    }

    return 1;
}
