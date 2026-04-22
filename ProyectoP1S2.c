#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>

//declaracion de estrcutura
struct producto{
    int id;
    char nombre[40];
    float precio;
    int stock;
};

//indicador global de los productos que se tienen en stock
int indiceArr = 10;

//funcion para inicializar la informacion del arreglo que sera el almacen.
void Almacen(struct producto objeto[]){
    //se inicializan los 10 primeros productos de forma estática.
    //se asignan los valores correspondientes a los atributos de la estructura.
    //se utiliza strcpy para la asignación de cadenas de caracteres.
    objeto[0].id = 1;
    strcpy(objeto[0].nombre, "Coca Cola");
    objeto[0].precio = 18.50;
    objeto[0].stock = 25;

    objeto[1].id = 2;
    strcpy(objeto[1].nombre, "Sabritas");
    objeto[1].precio = 17.00;
    objeto[1].stock = 30;

    objeto[2].id = 3;
    strcpy(objeto[2].nombre, "Gansito");
    objeto[2].precio = 15.00;
    objeto[2].stock = 20;

    objeto[3].id = 4;
    strcpy(objeto[3].nombre, "Agua Ciel");
    objeto[3].precio = 14.00;
    objeto[3].stock = 40;

    objeto[4].id = 5;
    strcpy(objeto[4].nombre, "Red Bull");
    objeto[4].precio = 42.00;
    objeto[4].stock = 15;

    objeto[5].id = 6;
    strcpy(objeto[5].nombre, "Kinder Delice");
    objeto[5].precio = 20.00;
    objeto[5].stock = 18;

    objeto[6].id = 7;
    strcpy(objeto[6].nombre, "Maruchan");
    objeto[6].precio = 18.00;
    objeto[6].stock = 22;

    objeto[7].id = 8;
    strcpy(objeto[7].nombre, "Takis Fuego");
    objeto[7].precio = 19.50;
    objeto[7].stock = 27;

    objeto[8].id = 9;
    strcpy(objeto[8].nombre, "Yakult");
    objeto[8].precio = 28.00;
    objeto[8].stock = 12;

    objeto[9].id = 10;
    strcpy(objeto[9].nombre, "Snickers");
    objeto[9].precio = 19.00;
    objeto[9].stock = 16;
}

//funcion usada en varias ocasiones para normalizar cadenas de texto a minúsculas.
void Minusculas(char *palabra){
    //ciclo que recorre la cadena hasta encontrar el carácter nulo '\0'.
    while(*palabra){
        //se convierte el carácter actual a minúscula.
        *palabra = tolower(*palabra);
        //se avanza el puntero a la siguiente posición de memoria.
        palabra ++;
    }
}

//funcion que imprimira mediante un for nuestro arreglo
void Imprimir(struct producto objeto[], int n){ 
   //Se itera sobre el arreglo desde el índice 0 hasta el límite establecido por indicearr.
   for ( int i = 0; i < n; i++){ 
        // Se imprimen los datos de cada estructura en el formato correspondiente.
        printf("\nNombre: %s", objeto[i].nombre);
        printf("\nPrecio: $ %.2f", objeto[i].precio);
        printf("\nStock: %i\n", objeto[i].stock);
        printf("-----------------------------");
    } 
}

//funcion que busca el indice del producto por su nombre
int Buscarid(struct producto objeto[],int n){
    char nombre[40];
    char temp[40];
    printf("Ingresa el nombre del producto: \n");
        //se lee la entrada ignorando saltos de línea residuales del buffer.
        scanf(" %[^\n]", nombre);
        //se normaliza la entrada a minúsculas.
        Minusculas(nombre);
        //se recorre el arreglo para buscar coincidencias.
        for(int i = 0; i < n; i++){
            //se utiliza una variable temporal para no modificar el dato original.
            strcpy(temp, objeto[i].nombre);
            Minusculas(temp);
            //si la comparación es exitosa (retorna 0), se devuelve el índice actual.
            if(strcmp(temp, nombre) == 0){
                return i;
            }
        }  
    //retorna -1 si el producto no es encontrado en el arreglo.
    return -1; 
}

//menu para buscar mostrando resultados por nombre exacto o rango de precio
void Buscar(struct producto *objeto, int n){
    int op;
    char nombre[40];
    char temp[40];
    float precio;
    int encontrado = 0; // Bandera para indicar si la búsqueda tuvo resultados.

    printf("\nBuscar producto\n");
    printf("1) Buscar por nombre\n");
    printf("2) Buscar por precio\n");
    printf("Selecciona una opcion: ");
    scanf("%i", &op);

    //estructura de control para seleccionar el criterio de búsqueda.
    switch(op){
        case 1:
            //busqueda por coincidencia exacta de nombre.
            printf("Ingresa el nombre del producto: ");
            scanf(" %[^\n]", nombre);
            Minusculas(nombre);
            for(int i = 0; i < n; i++){
                //se utiliza notación de punteros para acceder a los atributos del objeto.
                strcpy(temp, (objeto+i)->nombre);
                Minusculas(temp);
                if(strcmp(temp, nombre) == 0){
                    printf("\nProducto encontrado\n");
                    printf("Nombre: %s\n", (objeto+i)->nombre);
                    printf("Precio: $ %.2f\n", (objeto+i)->precio);
                    printf("Stock: %i\n", (objeto+i)->stock);
                    encontrado = 1; // Se actualiza el estado de la búsqueda a exitoso.
                }
            }
            if(!encontrado){ //verificación de resultados nulos.
                printf("\nProducto no encontrado\n");
            }
        break;
        case 2:
            // busqueda por aproximación de precio.
            printf("Ingresa el precio a buscar: ");
            scanf("%f", &precio);
            //se define un margen de búsqueda de +- 1 unidad.
            float min = precio - 1;
            float max = precio + 1;
            printf("\nProductos en rango $%.2f - $%.2f\n", min, max);
            for(int i = 0; i < n; i++){
                //condición para verificar si el precio se encuentra dentro del rango establecido.
                if((objeto+i)->precio >= min && (objeto+i)->precio <= max){
                    printf("\nProducto encontrado\n");
                    printf("Nombre: %s\n", (objeto+i)->nombre);
                    printf("Precio: $ %.2f\n", (objeto+i)->precio);
                    printf("Stock: %i\n", (objeto+i)->stock);
                    encontrado = 1;
                }
            }
            if(!encontrado){
                printf("\nProducto no encontrado\n");
            }
        break;
        default:
            printf("Opcion no valida\n");
    }
}

//funcion para agregar nuevos productos usando el indiceArr
void registrar(struct producto objeto[],int n){
    char nombre[40];
    int stock;
    float precio;

    //se itera a partir del índice global actual para no sobreescribir datos existentes.
    for ( int i = indiceArr; i < 10 + n; i++){   
        objeto[i].id = indiceArr + 1; // Se asigna un identificador consecutivo.
        //se solicitan y almacenan los datos ingresados por el usuario.
        printf("\nIngresa tu Producto");
        printf("Nombre: \n");
        scanf(" %[^\n]", nombre);
        strcpy(objeto[i].nombre, nombre);
        printf("Precio: \n");
        scanf("%f", &precio);
        objeto[i].precio = precio;
        printf("Stock: \n");
        scanf("%i", &stock);
        objeto[i].stock = stock;
        indiceArr ++; //se incrementa el contador global tras cada registro.
    }
}

//funcion para borrar un producto recorriendo los demas a la izquierda
void Eliminar(struct producto objeto[]){
    int id = Buscarid(objeto, indiceArr);

    if(id != -1){
        //se empieza un ciclo justo en el índice del eliminado.
        for(int i = id; i < indiceArr - 1; i++){
            //se clona el objeto a la posicion actual.
            //sd recorre todos un lugar a la izquierda para ocupar el lugar recien eliminado.
            objeto[i] = objeto[i + 1];
        }
        //se restas 1 al total global ya que se acaba de eliminar uno
        indiceArr --;
        printf("Producto eliminado\n");
    }
}

//funcion para modificar los datos de un producto especifico
void actualizar(struct producto objeto[]){ //primero se busca lo que se va a actualizar
    int id = Buscarid(objeto, indiceArr);

    if(id != -1){
        int op;

        printf("\n---Actualizar producto---\n");
        printf("1) Cambiar nombre\n");
        printf("2) Cambiar precio\n");
        printf("3) Cambiar stock\n");
        printf("4) Cambiar todo\n");
        printf("Selecciona una opcion: ");
        scanf("%i", &op);

        // Un switch sencillo para sobreescribir únicamente el dato que el usuario eligió.
        //se accede directamente por el id.
        switch(op){
            case 1:
                printf("Nuevo nombre: ");
                scanf(" %[^\n]", objeto[id].nombre);
            break;
            case 2:
                printf("Nuevo precio: ");
                scanf("%f", &objeto[id].precio);
            break;
            case 3:
                printf("Nuevo stock: ");
                scanf("%i", &objeto[id].stock);
            break;
            case 4:
                //funcion que pide y sobreescribe todo
                printf("Nuevo nombre: ");
                scanf(" %[^\n]", objeto[id].nombre);
                printf("Nuevo precio: ");
                scanf("%f", &objeto[id].precio);
                printf("Nuevo stock: ");
                scanf("%i", &objeto[id].stock);
            break;
            default:
            printf("Opcion no valida\n");
        }
        printf("\nProducto actualizado\n");
    }
    else{
        printf("Producto no encontrado\n");
    }
}

//funcion principal con el menu iterativo
void main(){
    struct producto objeto[30]; //separacion de 30 lugares en memoria para productos.
    Almacen(objeto); //se manda a llamar la funcion que pre llena los 10 primeros objetos.
    int nproductos;
    int op;
    int res = 0;
    do
    {
        printf("\n----------Menu----------\n");
        printf("1) Imprime el almacen\n");
        printf("\n2) Agregar productos\n");
        printf("3) Buscar un producto\n");
        printf("4) Eliminar un producto\n");
        printf("5) Actualizar un producto\n");
        printf("6) Salir\n");
        scanf("%i", &op);
        switch (op)
        {
        case 1:
            Imprimir(objeto, indiceArr);
            break;
        case 2:
            printf("Cuantos productos deseas agregar?\n");
            scanf("%i", &nproductos);//validador para el arreglo
            if(indiceArr + nproductos > 30){
                printf("No hay espacio suficiente en el almacen\n");
                }else{
                    registrar(objeto, nproductos);
                }
            break; 
        case 3:
            Buscar(objeto,indiceArr);
            break;
        case 4:
            Eliminar(objeto);
            break;
        case 5:
            actualizar(objeto);
            break;
        default://verificador
            printf("Esa opcion no existe");
            break;
        }
    } while (op != 6); //se repetira hasta que se elija esta opcion.
}

/*
Jonathan Isaac Silva Sanchez
*/