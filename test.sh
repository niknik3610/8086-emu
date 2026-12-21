TARGET_DIR=out

mkdir -p $TARGET_DIR
g++ --debug ./8086sim.cpp --output ./$TARGET_DIR/a.out
./$TARGET_DIR/a.out $1 > ./$TARGET_DIR/out.asm
nasm ./$TARGET_DIR/out.asm
diff ./$TARGET_DIR/out $1
cat ./$TARGET_DIR/out.asm

