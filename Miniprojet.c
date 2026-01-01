#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Event {
    int id;
    char nom[100];
    char lieu[100];
    int capacite;
    struct Event *prev;
    struct Event *next;
} Event;

typedef struct Participant {
    int id;
    char nom[50];
    char prenom[50];
    int eventId;
    struct Participant *prev;
    struct Participant *next;
} Participant;

Event *events = NULL;
Participant *participants = NULL;

void ajouterEvent() {
    Event *e = (Event*)malloc(sizeof(Event));

    printf("ID evenement: ");
    scanf("%d", &e->id);
    printf("Nom: ");
    scanf(" %[^\n]", e->nom);
    printf("Lieu: ");
    scanf(" %[^\n]", e->lieu);
    printf("Capacite: ");
    scanf("%d", &e->capacite);

    e->prev = NULL;
    e->next = events;
    if (events) events->prev = e;
    events = e;
}

void afficherEvents() {
    Event *tmp = events;
    if (tmp==NULL) {
        printf("Aucun evenement.\n");
    }
    while (tmp) {
        printf("ID:%d | %s | %s | %d places\n",
               tmp->id, tmp->nom, tmp->lieu, tmp->capacite);
        tmp = tmp->next;
    }
}

Event* rechercherEvent(int id) {
    Event *tmp = events;
    while (tmp) {
        if (tmp->id == id) return tmp;
        tmp = tmp->next;
    }
    return NULL;
}

void supprimerEvent() {
    int id;
    printf("ID evenement a supprimer: ");
    scanf("%d", &id);

    Event *e = rechercherEvent(id);
    if (e==NULL) {
        printf("Evenement introuvable.\n");
    }

    if (e->prev) e->prev->next = e->next;
    else events = e->next;

    if (e->next) e->next->prev = e->prev;

    free(e);
    printf("Evenement supprime.\n");
}

void ajouterParticipant() {
    Participant *p = malloc(sizeof(Participant));
    if (!p) return;

    printf("ID participant: ");
    scanf("%d", &p->id);
    printf("Nom: ");
    scanf(" %[^\n]", p->nom);
    printf("Prenom: ");
    scanf(" %[^\n]", p->prenom);
    printf("ID evenement: ");
    scanf("%d", &p->eventId);

    p->prev = NULL;
    p->next = participants;
    if (participants) participants->prev = p;
    participants = p;
}

void afficherParticipants() {
    Participant *tmp = participants;
    if (!tmp) {
        printf("Aucun participant.\n");
        return;
    }
    while (tmp) {
        printf("ID:%d | %s %s | Event:%d\n",
               tmp->id, tmp->prenom, tmp->nom, tmp->eventId);
        tmp = tmp->next;
    }
}

Participant* rechercherParticipant(int id) {
    Participant *tmp = participants;
    while (tmp) {
        if (tmp->id == id) return tmp;
        tmp = tmp->next;
    }
    return NULL;
}

void supprimerParticipant() {
    int id;
    printf("ID participant a supprimer: ");
    scanf("%d", &id);

    Participant *p = rechercherParticipant(id);
    if (!p) {
        printf("Participant introuvable.\n");
        return;
    }

    if (p->prev) p->prev->next = p->next;
    else participants = p->next;

    if (p->next) p->next->prev = p->prev;

    free(p);
    printf("Participant supprime.\n");
}

void sauvegarderEvents() {
    FILE *f = fopen("events.txt", "w");
    Event *tmp = events;
    while (tmp) {
        fprintf(f, "%d;%s;%s;%d\n",
                tmp->id, tmp->nom, tmp->lieu, tmp->capacite);
        tmp = tmp->next;
    }
    fclose(f);
}

void sauvegarderParticipants() {
    FILE *f = fopen("participants.txt", "w");
    Participant *tmp = participants;
    while (tmp) {
        fprintf(f, "%d;%s;%s;%d\n",
                tmp->id, tmp->nom, tmp->prenom, tmp->eventId);
        tmp = tmp->next;
    }
    fclose(f);
}

void chargerEvents() {
    FILE *f = fopen("events.txt", "r");
    if (!f) return;

    Event *e;
    while (1) {
        e = malloc(sizeof(Event));
        if (fscanf(f, "%d;%99[^;];%99[^;];%d\n",
                   &e->id, e->nom, e->lieu, &e->capacite) != 4) {
            free(e);
            break;
        }
        e->prev = NULL;
        e->next = events;
        if (events) events->prev = e;
        events = e;
    }
    fclose(f);
}

void chargerParticipants() {
    FILE *f = fopen("participants.txt", "r");
    if (!f) return;

    Participant *p;
    while (1) {
        p = malloc(sizeof(Participant));
        if (fscanf(f, "%d;%49[^;];%49[^;];%d\n",
                   &p->id, p->nom, p->prenom, &p->eventId) != 4) {
            free(p);
            break;
        }
        p->prev = NULL;
        p->next = participants;
        if (participants) participants->prev = p;
        participants = p;
    }
    fclose(f);
}

int main() {
    int choix;
    chargerEvents();
    chargerParticipants();

    do {
        printf("\n===== SPORTEVENTS =====\n");
        printf("1. Ajouter evenement\n");
        printf("2. Afficher evenements\n");
        printf("3. Rechercher evenement\n");
        printf("4. Supprimer evenement\n");
        printf("5. Ajouter participant\n");
        printf("6. Afficher participants\n");
        printf("7. Rechercher participant\n");
        printf("8. Supprimer participant\n");
        printf("0. Quitter\n");
        printf("Choix: ");
        scanf("%d", &choix);

        switch (choix) {
            case 1: ajouterEvent(); break;
            case 2: afficherEvents(); break;
            case 3: {
                int id;
                printf("ID evenement: ");
                scanf("%d", &id);
                Event *e = rechercherEvent(id);
                if (e) printf("%s | %s\n", e->nom, e->lieu);
                else printf("Introuvable\n");
                break;
            }
            case 4: supprimerEvent(); break;
            case 5: ajouterParticipant(); break;
            case 6: afficherParticipants(); break;
            case 7: {
                int id;
                printf("ID participant: ");
                scanf("%d", &id);
                Participant *p = rechercherParticipant(id);
                if (p) printf("%s %s\n", p->prenom, p->nom);
                else printf("Introuvable\n");
                break;
            }
            case 8: supprimerParticipant(); break;
        }
    } while (choix != 0);

    sauvegarderEvents();
    sauvegarderParticipants();
    return 0;
}
