TARGET_DIR=out

mkdir -p $TARGET_DIR
g++ --debug ./src/main.cpp --output ./$TARGET_DIR/a.out
# ./$TARGET_DIR/a.out $1 > ./$TARGET_DIR/out.asm
./$TARGET_DIR/a.out $1 

# nasm ./$TARGET_DIR/out.asm
# diff ./$TARGET_DIR/out $1
# cat ./$TARGET_DIR/out.asm

