int add(int a, int b) {
    return a + b;
}

int x = 5;
int y = 10;
int z;

if (x < y) {
    z = x + y;
} else {
    z = x - y;
}

while (x < y) {
    x = x + 1;
}

for (int i = 0; i < 5; i = i + 1) {
    y = y + 1;
}

add(x, y);