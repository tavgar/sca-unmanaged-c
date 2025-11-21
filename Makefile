CC = gcc
CFLAGS = -Ivendor/zlib -Ivendor/libpng -Ivendor/cJSON \
         -Ivendor/libcyaml/include -Ivendor/libyaml/include \
         -Ivendor/libtiff/libtiff -Ivendor/libjpeg \
         -Ivendor/curl/include -Ivendor/mbedtls/include -g

# Source files
SRCS_MAIN = src/main.c
SRCS_CJSON = vendor/cJSON/cJSON.c
SRCS_ZLIB = vendor/zlib/adler32.c vendor/zlib/crc32.c vendor/zlib/deflate.c \
            vendor/zlib/infback.c vendor/zlib/inffast.c vendor/zlib/inflate.c \
            vendor/zlib/inftrees.c vendor/zlib/trees.c vendor/zlib/zutil.c \
            vendor/zlib/compress.c vendor/zlib/uncompr.c vendor/zlib/gzclose.c \
            vendor/zlib/gzlib.c vendor/zlib/gzread.c vendor/zlib/gzwrite.c
SRCS_LIBPNG = vendor/libpng/png.c vendor/libpng/pngerror.c vendor/libpng/pngget.c \
              vendor/libpng/pngmem.c vendor/libpng/pngpread.c vendor/libpng/pngread.c \
              vendor/libpng/pngrio.c vendor/libpng/pngrtran.c vendor/libpng/pngrutil.c \
              vendor/libpng/pngset.c vendor/libpng/pngtrans.c vendor/libpng/pngwio.c \
              vendor/libpng/pngwrite.c vendor/libpng/pngwtran.c vendor/libpng/pngwutil.c

# New Dependencies (Minimal source set for presence check)
SRCS_LIBCYAML = vendor/libcyaml/src/mem.c
SRCS_LIBYAML = vendor/libyaml/src/api.c
SRCS_LIBTIFF = vendor/libtiff/libtiff/tif_version.c
SRCS_LIBJPEG = vendor/libjpeg/jerror.c
SRCS_CURL = vendor/curl/lib/version.c
SRCS_MBEDTLS = vendor/mbedtls/library/version.c

OBJS = $(SRCS_MAIN:.c=.o) $(SRCS_CJSON:.c=.o) $(SRCS_ZLIB:.c=.o) $(SRCS_LIBPNG:.c=.o) \
       $(SRCS_LIBCYAML:.c=.o) $(SRCS_LIBYAML:.c=.o) $(SRCS_LIBTIFF:.c=.o) \
       $(SRCS_LIBJPEG:.c=.o) $(SRCS_CURL:.c=.o) $(SRCS_MBEDTLS:.c=.o)

TARGET = sca_test

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
