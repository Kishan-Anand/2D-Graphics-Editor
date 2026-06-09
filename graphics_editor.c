#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define ROWS 25
#define COLS 60
#define MAX_OBJECTS 50

typedef struct {
    int type;   // 1 line, 2 rectangle, 3 circle, 4 triangle
    int x1, y1, x2, y2, x3, y3, r;
    int active;
} Object;

char canvas[ROWS][COLS];
Object objects[MAX_OBJECTS];
int count = 0;

void clearCanvas() {
    for (int i = 0; i < ROWS; i++)
        for (int j = 0; j < COLS; j++)
            canvas[i][j] = '_';
}

void plot(int x, int y) {
    if (x >= 0 && x < COLS && y >= 0 && y < ROWS)
        canvas[y][x] = '*';
}

void drawLine(int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1), dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;

    while (1) {
        plot(x1, y1);
        if (x1 == x2 && y1 == y2) break;

        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x1 += sx;
        }
        if (e2 < dx) {
            err += dx;
            y1 += sy;
        }
    }
}

void drawRectangle(int x1, int y1, int x2, int y2) {
    drawLine(x1, y1, x2, y1);
    drawLine(x2, y1, x2, y2);
    drawLine(x2, y2, x1, y2);
    drawLine(x1, y2, x1, y1);
}

void drawCircle(int cx, int cy, int r) {
    for (int angle = 0; angle < 360; angle++) {
        double rad = angle * 3.14159 / 180;
        int x = cx + r * cos(rad);
        int y = cy + r * sin(rad);
        plot(x, y);
    }
}

void drawTriangle(int x1, int y1, int x2, int y2, int x3, int y3) {
    drawLine(x1, y1, x2, y2);
    drawLine(x2, y2, x3, y3);
    drawLine(x3, y3, x1, y1);
}

void redrawCanvas() {
    clearCanvas();

    for (int i = 0; i < count; i++) {
        if (!objects[i].active) continue;

        if (objects[i].type == 1)
            drawLine(objects[i].x1, objects[i].y1, objects[i].x2, objects[i].y2);

        else if (objects[i].type == 2)
            drawRectangle(objects[i].x1, objects[i].y1, objects[i].x2, objects[i].y2);

        else if (objects[i].type == 3)
            drawCircle(objects[i].x1, objects[i].y1, objects[i].r);

        else if (objects[i].type == 4)
            drawTriangle(objects[i].x1, objects[i].y1, objects[i].x2, objects[i].y2,
                         objects[i].x3, objects[i].y3);
    }
}

void displayCanvas() {
    redrawCanvas();

    printf("\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++)
            printf("%c", canvas[i][j]);
        printf("\n");
    }
}

void addObject() {
    if (count >= MAX_OBJECTS) {
        printf("Object limit reached!\n");
        return;
    }

    Object obj;
    obj.active = 1;

    printf("\n1. Line\n2. Rectangle\n3. Circle\n4. Triangle\n");
    printf("Choose object type: ");
    scanf("%d", &obj.type);

    if (obj.type == 1) {
        printf("Enter x1 y1 x2 y2: ");
        scanf("%d %d %d %d", &obj.x1, &obj.y1, &obj.x2, &obj.y2);
    }
    else if (obj.type == 2) {
        printf("Enter top-left x1 y1 and bottom-right x2 y2: ");
        scanf("%d %d %d %d", &obj.x1, &obj.y1, &obj.x2, &obj.y2);
    }
    else if (obj.type == 3) {
        printf("Enter center x y and radius: ");
        scanf("%d %d %d", &obj.x1, &obj.y1, &obj.r);
    }
    else if (obj.type == 4) {
        printf("Enter x1 y1 x2 y2 x3 y3: ");
        scanf("%d %d %d %d %d %d",
              &obj.x1, &obj.y1, &obj.x2, &obj.y2, &obj.x3, &obj.y3);
    }
    else {
        printf("Invalid object type!\n");
        return;
    }

    objects[count] = obj;
    printf("Object added with ID: %d\n", count);
    count++;
}

void listObjects() {
    printf("\nObjects:\n");
    for (int i = 0; i < count; i++) {
        if (objects[i].active) {
            printf("ID %d: ", i);

            if (objects[i].type == 1) printf("Line\n");
            else if (objects[i].type == 2) printf("Rectangle\n");
            else if (objects[i].type == 3) printf("Circle\n");
            else if (objects[i].type == 4) printf("Triangle\n");
        }
    }
}

void deleteObject() {
    int id;
    listObjects();

    printf("Enter object ID to delete: ");
    scanf("%d", &id);

    if (id >= 0 && id < count && objects[id].active) {
        objects[id].active = 0;
        printf("Object deleted successfully.\n");
    } else {
        printf("Invalid ID.\n");
    }
}

void modifyObject() {
    int id;
    listObjects();

    printf("Enter object ID to modify: ");
    scanf("%d", &id);

    if (id < 0 || id >= count || !objects[id].active) {
        printf("Invalid ID.\n");
        return;
    }

    printf("Re-enter details for this object.\n");

    if (objects[id].type == 1) {
        printf("Enter x1 y1 x2 y2: ");
        scanf("%d %d %d %d", &objects[id].x1, &objects[id].y1,
              &objects[id].x2, &objects[id].y2);
    }
    else if (objects[id].type == 2) {
        printf("Enter top-left x1 y1 and bottom-right x2 y2: ");
        scanf("%d %d %d %d", &objects[id].x1, &objects[id].y1,
              &objects[id].x2, &objects[id].y2);
    }
    else if (objects[id].type == 3) {
        printf("Enter center x y and radius: ");
        scanf("%d %d %d", &objects[id].x1, &objects[id].y1, &objects[id].r);
    }
    else if (objects[id].type == 4) {
        printf("Enter x1 y1 x2 y2 x3 y3: ");
        scanf("%d %d %d %d %d %d",
              &objects[id].x1, &objects[id].y1,
              &objects[id].x2, &objects[id].y2,
              &objects[id].x3, &objects[id].y3);
    }

    printf("Object modified successfully.\n");
}

int main() {
    int choice;
    clearCanvas();

    while (1) {
        printf("\n===== 2D Graphics Editor =====\n");
        printf("1. Add Object\n");
        printf("2. Delete Object\n");
        printf("3. Modify Object\n");
        printf("4. Display Canvas\n");
        printf("5. List Objects\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addObject(); break;
            case 2: deleteObject(); break;
            case 3: modifyObject(); break;
            case 4: displayCanvas(); break;
            case 5: listObjects(); break;
            case 6: printf("Exiting...\n"); return 0;
            default: printf("Invalid choice!\n");
        }
    }
}
