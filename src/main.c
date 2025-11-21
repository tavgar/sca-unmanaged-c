#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cJSON.h"
#include "png.h"
#include "zlib.h"

// New Dependencies
#include "cyaml/cyaml.h"
#include "yaml.h"
#include "tiffio.h"
#include "jpeglib.h"
#include "curl/curl.h"
#include "mbedtls/version.h"

void print_versions() {
    printf("SCA Unmanaged C Project\n");
    printf("-----------------------\n");
    printf("zlib version: %s\n", zlibVersion());
    printf("libpng version: %s\n", PNG_LIBPNG_VER_STRING);
    printf("cJSON version: %s\n", cJSON_Version());
    
    // Print versions/info for new deps where easy
    printf("curl version: %s\n", curl_version());
    char mbedtls_ver[32];
    mbedtls_version_get_string(mbedtls_ver);
    printf("mbedtls version: %s\n", mbedtls_ver);
    printf("libtiff version: %s\n", TIFFGetVersion());
    printf("-----------------------\n");
}

void test_cjson() {
    const char *json_string = "{\"name\": \"SCA Test\", \"valid\": true}";
    cJSON *json = cJSON_Parse(json_string);
    if (json == NULL) {
        const char *error_ptr = cJSON_GetErrorPtr();
        if (error_ptr != NULL) {
            fprintf(stderr, "Error before: %s\n", error_ptr);
        }
        return;
    }
    
    const char *name = cJSON_GetObjectItemCaseSensitive(json, "name")->valuestring;
    printf("cJSON parsed name: %s\n", name);
    
    cJSON_Delete(json);
}

void test_png() {
    // Minimal libpng usage to ensure it links
    png_structp png_ptr = png_create_write_struct(PNG_LIBPNG_VER_STRING, NULL, NULL, NULL);
    if (!png_ptr) {
        fprintf(stderr, "Could not allocate write struct\n");
        return;
    }

    png_infop info_ptr = png_create_info_struct(png_ptr);
    if (!info_ptr) {
        png_destroy_write_struct(&png_ptr, (png_infopp)NULL);
        fprintf(stderr, "Could not allocate info struct\n");
        return;
    }

    printf("libpng initialized successfully.\n");
    png_destroy_write_struct(&png_ptr, &info_ptr);
}

void test_new_deps() {
    // libyaml
    yaml_parser_t parser;
    if(!yaml_parser_initialize(&parser)) {
        fprintf(stderr, "Failed to initialize yaml parser\n");
    } else {
        printf("libyaml initialized.\n");
        yaml_parser_delete(&parser);
    }

    // libcyaml (just a struct usage to show dependency)
    cyaml_config_t config = {
        .log_level = CYAML_LOG_WARNING,
        .log_fn = cyaml_log,
        .mem_fn = cyaml_mem,
    };
    printf("libcyaml config struct created.\n");

    // libjpeg
    struct jpeg_error_mgr jerr;
    struct jpeg_decompress_struct cinfo;
    cinfo.err = jpeg_std_error(&jerr);
    jpeg_create_decompress(&cinfo);
    printf("libjpeg decompress struct created.\n");
    jpeg_destroy_decompress(&cinfo);
}

int main() {
    print_versions();
    test_cjson();
    test_png();
    test_new_deps();
    return 0;
}
