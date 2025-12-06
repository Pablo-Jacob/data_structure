# Descripción General

Este programa proporciona un entorno interactivo para trabajar con distintas **estructuras de datos**
y para **simular algoritmos de gestión de memoria**, incluyendo **Primer Ajuste**, **Mejor Ajuste**,
**Peor Ajuste** y **Siguiente Ajuste**.

El sistema ofrece un **menú principal** y **submenús independientes** para cada módulo, permitiendo
al usuario insertar, eliminar, visualizar y guardar la información de manera organizada. Todas las
estructuras y asignaciones de memoria pueden almacenarse en el archivo *estructuras.txt*.

---

### Requisitos del Sistema

- **Sistema Operativo:** Windows 7, 8, 10 o superior.
- **Compilador:** Dev-C++, Code::Blocks o cualquier otro entorno compatible con el estándar **C++98*.

---

### Archivos Generados

- **estructuras.txt:** Contiene el estado guardado de las estructuras de datos y de las asignaciones de memoria realizadas durante la ejecución del programa.
- No se requieren archivos de configuración adicionales.

### Menu Principal

Al ejecutar el programa se mostrará el menú principal.
Selecciona la opción deseada ingresando su número y presiona Enter.

---

### Estructuras Disponibles

Cada módulo incluye un submenú propio, donde podrás realizar operaciones específicas.

1. **Lista Enlazada**
Permite:
- Insertar elementos al inicio o al final.
- Eliminar nodos por valor.
- Visualizar los elementos.
- Guardar la estructura en archivo.

2. **Pila**
Implementación clásica **LIFO (Last In, First Out)**, permitiendo:
- Apilar (push) elementos.
- Desapilar (pop).
- Mostrar su contenido.
- Guardar en archivo.

3. **Árbol Binario**
Incluye:
- Inserción de nodos.
- Eliminación.
- Visualización gráfica mediante sangrías.

4. **Árbol AVL**
Versión auto-balanceada del árbol binario, con rotaciones internas.

5. **Árbol B**
Estructura balanceada por niveles. Permite:
- Insertar claves.
- Visualizar por niveles.
- Eliminación parcial (aplicable a nodos hoja).

6. **Tabla Hash**
Implementación con encadenamiento por listas, permitiendo almacenar cadenas en índices calculados mediante una función hash personalizada.

---

### Algoritmos de Gestión de Memoria

Los módulos de administración de memoria trabajan con bloques previamente definidos por el usuario.

7. **Primer Ajuste**
Asigna el proceso al **primer bloque libre** con espacio suficiente.

8. **Mejor Ajuste**
Selecciona el **bloque libre más pequeño** que pueda almacenar el proceso, reduciendo fragmentación interna.

9. **Peor Ajuste**
Elige el **bloque de mayor tamaño**, favoreciendo bloques residuales grandes.

10. **Siguiente Ajuste**
Similar al Primer Ajuste, pero la búsqueda inicia desde la **última posición utilizada**.

**Nota importante:** Al ingresar por primera vez a cualquier algoritmo de memoria, el sistema solicitará la cantidad y tamaño de los bloques disponibles.

---

### Como Guardar en Archivo

Cada estructura o algoritmo posee una opción explícita para **guardar su estado actual** en el archivo
*estructuras.txt*. El archivo se crea o actualiza automáticamente según sea necesario.

---

### Notas y Recomendaciones

- Las estructuras de datos **no comparten información** entre sí.
- Ingresa siempre valores válidos (por ejemplo, enteros positivos para claves o tamaños).
- No edites manualmente *estructuras.txt* mientras el programa esté en ejecución, para evitar inconsistencias.

---

### Salida del Programa

Para cerrar el sistema, selecciona la opción 11 en el menú principal. Esto finalizará la ejecución de forma segura.