/**
 * @file
 * @brief Implementacion del API de gestion de versiones
 * @author Erwin Meza Vega <emezav@unicauca.edu.co>
 * @author Isabela Sanchez Saavedra <isanchez@unicauca.edu.co>
 * @author Isabela Mosquera Fernandez <isabelamosquera@unicauca.edu.co>
 * @copyright MIT License
*/

#include "versions.h"

/**
 * @brief Crea una version en memoria del archivo
 * Valida si el archivo especificado existe y crea su hash
 * @param filename Nombre del archivo
 * @param hash Hash del contenido del archivo
 * @param comment Comentario
 * @param result Nueva version en memoria
 *
 * @return Resultado de la operacion
 */
return_code create_version(char * filename, char * comment, file_version * result);

/**
 * @brief Verifica si existe una version para un archivo
 *
 * @param filename Nombre del archivo
 * @param hash Hash del contenido
 *
 * @return 1 si la version existe, 0 en caso contrario.
 */
int version_exists(char * filename, char * hash);

/**
 * @brief Obtiene el hash de un archivo.
 * @param filename Nombre del archivo a obtener el hash
 * @param hash Buffer para almacenar el hash (HASH_SIZE)
 * @return Referencia al buffer, NULL si ocurre error
 */
char *get_file_hash(char * filename, char * hash);

/**
 * @brief Copia un archivo
 *
 * @param source Archivo fuente
 * @param destination Destino
 *
 * @return
 */
int copy(char * source, char * destination);

/**
* @brief Almacena un archivo en el repositorio
*
* @param filename Nombre del archivo
* @param hash Hash del archivo: nombre del archivo en el repositorio
*
* @return
*/
int store_file(char * filename, char * hash);

/**
* @brief Almacena un archivo en el repositorio
*
* @param hash Hash del archivo: nombre del archivo en el repositorio
* @param filename Nombre del archivo
*
* @return
*/
int retrieve_file(char * hash, char * filename);

/**
 * @brief Adiciona una nueva version de un archivo.
 *
 * @param filename Nombre del archivo.
 * @param comment Comentario de la version.
 * @param hash Hash del contenido.
 *
 * @return 1 en caso de exito, 0 en caso de error.
 */
int add_new_version(file_version * v);


return_code create_version(char * filename, char * comment, file_version * result) {
	struct stat st;
    
    // 1. Validar que el archivo existe y es un archivo regular
    if (stat(filename, &st) != 0 || !S_ISREG(st.st_mode)) {
        printf("El archivo no existe o no es un archivo regular.\n"); // Mensaje de error
        return VERSION_ERROR;
    }

    // 2. Obtener y guardar el hash del archivo
    if (get_file_hash(filename, result->hash) == NULL) {
        printf("Error al obtener el hash del archivo.\n"); // Mensaje de error
        return VERSION_ERROR;
    }

    // 3. Llenar la estructura result
    strncpy(result->filename, filename, sizeof(result->filename) - 1);
    result->filename[sizeof(result->filename) - 1] = '\0';
    strncpy(result->comment, comment, sizeof(result->comment) - 1);
    result->comment[sizeof(result->comment) - 1] = '\0';

    return VERSION_CREATED;
}

return_code add(char * filename, char * comment) {

	file_version v;
     return_code result;


    // 1. Crear la nueva versión en memoria
    result = create_version(filename, comment, &v);
    
    if (result != VERSION_CREATED) {
        printf("Error al crear la versión: %d\n", result); // Mensaje de error
        return result;
    }

    // 2. Verificar si ya existe una versión con el mismo hash
    if (version_exists(v.filename, v.hash) == 1) {
        return VERSION_ALREADY_EXISTS;
    }

    // 3. Almacenar el archivo en el repositorio
    if (store_file(v.filename, v.hash) != 1) {
        printf("Error al almacenar el archivo: %s\n", v.filename); // Mensaje de error
        return VERSION_ERROR;
    }

    // 4. Agregar un nuevo registro al archivo versions.db
    if (add_new_version(&v) != 1) {
        return VERSION_ERROR;
    }

    return VERSION_ADDED;
}

int add_new_version(file_version * v) {
	FILE *fp = fopen(".versions/versions.db", "ab");
    if (!fp) return 0;

    if(fwrite(v, sizeof(file_version), 1, fp) != 1){
    	fclose(fp);
		return 0;

	}
	fclose(fp);
    return 1;
}


void list(char * filename) {
	FILE *fp;
    file_version r;
    int found = 0;
    int num = 1;

    fp = fopen(".versions/versions.db", "rb");
    if (fp == NULL) {
        perror("fopen");
        return;
    }

    while (fread(&r, sizeof(file_version), 1, fp) == 1) {
        if (filename == NULL || strcmp(r.filename, filename) == 0) {
            if (filename != NULL) {
                printf("Version: %d\n", num++);
            }
            printf("Archivo: %s\n", r.filename);
            printf("Hash: %s\n", r.hash);
            printf("Comentario: %s\n", r.comment);
            printf("--------------------------------\n");
            found = 1;
        }
    }

    if (!found) {
        if (filename != NULL) {
            printf("No se encontraron versiones para el archivo: %s\n", filename);
        } else {
            printf("No se encontraron archivos en el repositorio.\n");
        }
    }

    fclose(fp);

}

char *get_file_hash(char * filename, char * hash) {
	char *comando;
	FILE * fp;
	struct stat s;

	if(stat(filename, &s) < 0 || !S_ISREG(s.st_mode)){
		perror("stat");
		return NULL;
	}

	sha256_hash_file_hex(filename, hash);
	
	return hash;

}

int copy(char * source, char * destination) {
	FILE *src, *dest;
    char buffer[1024];
    size_t bytes;

    src = fopen(source, "rb");
    if (!src){
        perror("Error al abrir el archivo fuente en modo lectura binaria");
        return 0; 
    }

    dest = fopen(destination, "wb");
    if (!dest) {
        perror("Error al abrir el archivo destino en modo escritura binaria");
        fclose(src);
        return 0; 
    }

    // Lee del archivo fuente y escribe en el archivo destino
    while ((bytes = fread(buffer, 1, sizeof(buffer), src)) > 0) {
        if (fwrite(buffer, 1, bytes, dest) != bytes) {
            perror("Error al escribir en el archivo destino");
            fclose(src);
            fclose(dest);
            return 0;
        }
    }

    // Cierra ambos archivos
    fclose(src);
    fclose(dest);

    return 1;
}

int version_exists(char * filename, char * hash) {
	FILE *fp = fopen(".versions/versions.db", "rb");
    if (!fp) return 0;

    file_version v;
    while (fread(&v, sizeof(file_version), 1, fp)) {
        if (strcmp(v.filename, filename) == 0 && strcmp(v.hash, hash) == 0) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

int get(char * filename, int version) {
	FILE *fp;
    file_version r;
    int current_version = 1;

    fp = fopen(".versions/versions.db", "rb");
    if (fp == NULL) {
        perror("fopen");
        return 0;
    }

    while (fread(&r, sizeof(file_version), 1, fp) == 1) {
        if (strcmp(r.filename, filename) == 0) {
            if (current_version == version) {
                fclose(fp);
                return retrieve_file(r.hash, filename);
            }
            current_version++;
        }
    }

    fclose(fp);
    return 0;
}


int store_file(char * filename, char * hash) {
	char dst_filename[PATH_MAX];
	snprintf(dst_filename, PATH_MAX, "%s/%s", VERSIONS_DIR, hash);    
	return copy(filename, dst_filename);
}

int retrieve_file(char * hash, char * filename) {
	char src_filename[PATH_MAX];
	snprintf(src_filename, PATH_MAX, "%s/%s", VERSIONS_DIR, hash);

	return copy(src_filename, filename);
}
