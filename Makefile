CFLAGS = -m32 -std=gnu99 -O2 \
         -Wall -Werror -Wformat-security -Wignored-qualifiers \
         -Winit-self -Wswitch-default -Wfloat-equal \
         -Wpointer-arith -Wtype-limits -Wempty-body \
         -Wno-logical-op -Wstrict-prototypes \
         -Wold-style-declaration -Wold-style-definition \
         -Wmissing-parameter-type -Wmissing-field-initializers \
         -Wnested-externs -Wno-pointer-sign -Wno-unused-result \
         -DROOT_BISECTION -DRECTANGLE_METHOD -lm
NASMFLAGS = -DUNIX -f elf -Werror

TARGET = program

OBJS = main.o root.o integral.o funcs.o

all: $(TARGET)

$(TARGET): $(OBJS)
	gcc $(CFLAGS) -o $(TARGET) $(OBJS)

main.o: main.c funcs.h
	gcc $(CFLAGS) -c main.c

root.o: root.c funcs.h
	gcc $(CFLAGS) -c root.c

integral.o: integral.c funcs.h
	gcc $(CFLAGS) -c integral.c

funcs.o: funcs.asm
	nasm $(NASMFLAGS) funcs.asm -o funcs.o

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean