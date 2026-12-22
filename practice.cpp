#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

struct Persona {
    char Surname[100];
    char Name[100];
    size_t age;
    size_t ID;
};

struct point {
    int x;
    int y;
    struct point *next;
};

struct point *addToHead(struct point **list, int x, int y);

// Добавление в хвост
struct point *addToTail(struct point **list, int x, int y)
{
    struct point *PtrIx = (struct point*) malloc(sizeof(struct point));
    if (PtrIx) {
        PtrIx->x = x;
        PtrIx->y = y;
        PtrIx->next = NULL;

        if (*list == NULL) {
            *list = PtrIx;
        } else {
            struct point *current = *list;
            for (; current->next; current = current->next);
            current->next = PtrIx;
        }
        return PtrIx;
    }
    return NULL;
}

// Добавление перед элементом с координатами (xx, yy)
struct point *addBefore(struct point **list, int xx, int yy, int x, int y)
{
    if (*list == NULL)
        return NULL;

    if ((*list)->x == xx && (*list)->y == yy)
        return addToHead(list, x, y);

    struct point *current = *list;
    for (; current->next && (current->next->x != xx || current->next->y != yy);
         current = current->next);

    if (current->next == NULL)
        return NULL;

    struct point *PtrIx = (struct point*) malloc(sizeof(struct point));
    if (PtrIx) {
        PtrIx->x = x;
        PtrIx->y = y;
        PtrIx->next = current->next;
        current->next = PtrIx;
    }
    return PtrIx;
}

struct point *addToHead(struct point **list, int x, int y)
{
    struct point *PtrIx = (struct point*) malloc(sizeof(struct point));
    if (PtrIx) {
        PtrIx->x = x;
        PtrIx->y = y;
        PtrIx->next = *list;
        *list = PtrIx;
        return PtrIx;
    }
    return NULL;
}

int main(void)
{
    // Доступ к полю структуры через указатель:
    // (*prsC).Surname — сначала разыменовали указатель, потом взяли поле.
    struct Persona prsA = {"Sidorov", "Maksim", 21, 778899};
    struct Persona *prsC = &prsA;
    printf("%s\n", (*prsC).Surname);

    struct point *head = NULL;
    addToTail(&head, 2, 7);
    addToTail(&head, 8, 3);
    addToTail(&head, 5, 1);

    // 3) Если current последний, то current->next равен NULL.
    // Новый узел получит next = NULL и нормально встанет в конец списка.
    struct point *current = head;
    for (; current->next; current = current->next);

    struct point *PtrIx = (struct point*) malloc(sizeof(struct point));
    if (current && PtrIx) {
        PtrIx->x = 9;
        PtrIx->y = 2;
        PtrIx->next = current->next;
        current->next = PtrIx;
    }

    addBefore(&head, 8, 3, 4, 6);

    // 2) Почему условие `current && (current->x != xx || ...)` безопасно:
    // оператор && считается слева направо. Если current равен NULL,
    // правая часть уже не вычисляется, поэтому обращения по пустому адресу нет.
    int xx = 4, yy = 6;
    current = head;
    for (; current && (current->x != xx || current->y != yy);
         current = current->next);

    for (struct point *ptrIx = head; ptrIx; ptrIx = ptrIx->next)
        printf("point(%d,%d)\n", ptrIx->x, ptrIx->y);

    while (head) {
        struct point *next = head->next;
        free(head);
        head = next;
    }

    // 1) Какая из функций addToHead рабочая и где больше возможностей:
    // 1) void (struct point *list) — не подходит: внутрь приходит копия указателя,
    //    снаружи head не обновится, новый узел потеряется.
    // 2) struct point* (struct point *list) — сработает, только если написать
    //    head = addToHead(head, x, y); иначе голова останется старой.
    // 3) bool (struct point **list) — рабочая, меняет голову по адресу,
    //    но возвращает только true/false, адрес узла не получить.
    // 4) struct point* (struct point **list) — самый удобный вариант:
    //    и сам head меняет, и отдаёт указатель на созданный узел (или NULL).

    return 0;
}
