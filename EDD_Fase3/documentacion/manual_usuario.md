# CinemaUsac - Manual de Usuario

Bienvenido a **CinemaUsac**, el sistema de gestión corporativo diseñado específicamente para facilitar tanto la administración completa de un complejo de cines como para brindar a los clientes la mejor experiencia de compra y reservación. Este manual te guiará de forma estructurada a través del ecosistema de la aplicación.

---

## 1. Ingreso y Registro (Login)

La entrada principal a la plataforma garantiza que todos los datos estén segmentados correctamente entre personal administrativo y clientes.

![Pantalla de Login](./images/login.png)

### Iniciar Sesión en el Sistema
Al abrir la aplicación, te encontrarás con los campos de acceso. Dependiendo de tu rol en el sistema:
- **Usuario Cliente:** Debes ingresar tu correo electrónico registrado y tu contraseña personal.
- **Administrador Institucional:** Se han configurado credenciales maestras predefinidas en el sistema (`AdminCine@gmail.com`). Al iniciar con estas credenciales, el sistema te redirigirá automáticamente al **Panel de Administrador**, otorgándote permisos totales de modificación.

### Registro de Nuevos Clientes
Para los usuarios que visitan el cine por primera vez, el botón **"Registrarse"** abre un flujo simplificado. Solo necesitas proveer:
1. Tu nombre completo.
2. Tu correo electrónico (el cual será validado para que no existan cuentas duplicadas).
3. Tu número telefónico.
4. Tu contraseña.

Una vez llenados los datos, el algoritmo interno de CinemaUsac procesará tu perfil y te **asignará un ID único secuencial**. Este ID será tu número de membresía y sirve como identificador absoluto dentro de la base de datos de clientes.

![Pantalla de Registros](./images/registros.png)

---

## 2. Panel de Administrador

Esta es la consola de mando. Aquí recae la responsabilidad de mantener la cartelera actualizada y administrar el flujo de operaciones.

### Gestión Avanzada de Películas y Catálogo
La ventana central te presentará una tabla interactiva con todas las películas activas en la cartelera. 

![Cartelera Disponible](./images/cartelera_disponible.png)

- **Inserción de Contenido:** El formulario de la izquierda te permite nutrir la base de datos. Debes proveer el Título, Género, Duración exacta en minutos y Clasificación. Además, podrás especificar rangos de fechas (Estreno y Fin) para delimitar la presencia de la cinta en el cine. Haz clic en "Agregar Película" para inyectarla al árbol de memoria y persistirla permanentemente.
- **Edición y Visualización de Funciones:** Al hacer clic izquierdo en cualquier película de la tabla, se abrirá un menú contextual. Este menú te permitirá ver a detalle qué funciones (Horarios y Salas) se han habilitado para esa película en específico. También, desde ahí mismo podrás programar nuevas funciones.

![Funciones de Película](./images/funciones.png)

### Auditoría y Visor de Reportes (Graphviz)
Una de las funcionalidades más potentes del panel administrador es la **Reportería Visual**. 

![Sección de Reportes](./images/reportes.png)

En la sección de reportes, puedes seleccionar qué estructura interna deseas auditar (Catálogo de Películas, Catálogo Global de Funciones, Base de datos de Clientes, etc.). Al solicitar el reporte:
1. El motor compilará la información binaria y generará una representación gráfica perfecta de la estructura de memoria de ese instante.
2. Interactivamente, el sistema mandará a abrir automáticamente tu **Visor de Imágenes predeterminado de Windows** para que analices el grafo generado, sin que tengas que ir a buscarlo a ninguna carpeta.

---

## 3. Panel de Cliente

La interfaz del cliente ha sido diseñada con metodologías de Experiencia de Usuario (UX) modernas, priorizando la agilidad de interacción.

### Exploración Dinámica de Cartelera
Al ingresar, tendrás frente a ti el catálogo de cine. 
- **Filtro Inteligente en Tiempo Real:** En la barra superior, al comenzar a teclear el nombre de una película, el sistema filtrará instintivamente las filas de la tabla sin necesidad de presionar teclas adicionales (Eventos dinámicos de texto). Si borras el texto, toda la cartelera regresará de forma fluida.

![Cartelera del Cliente](./images/cartelera_cliente.png)

Al confirmar tu búsqueda, se desplegará una alerta detallada. Esta no solo contendrá la sinopsis técnica (duración, género, idioma), sino que además cargará del sistema global la **Lista de Funciones Activas**, mostrando el código de la función, la sala y los horarios exactos en los que puedes ir a verla.

### Reserva Interactiva de Butacas (Matriz Dispersa)
El corazón de la experiencia del cliente es el módulo de reservas. Una vez que sabes a qué función asistir, entrarás a este panel interactivo:
1. Observarás un mapa topológico (Matriz) que ilustra con exactitud qué asientos de la sala están libres y cuáles han sido ocupados previamente por otros usuarios.
2. Ingresa la coordenada de la `Fila` y la `Columna` en las casillas correspondientes y presiona **"Reservar Asiento"**. Automáticamente la matriz gráfica se actualizará mostrando tu lugar como ocupado y el sistema guardará la transacción permanentemente.

![Reservar Asientos](./images/reservar_acientos.png)

### Fidelización: Promociones y Perfil Personal
En el panel lateral dispones de acceso total a tu perfil:
- **Mi Cuenta:** Ajusta tus credenciales, nombre o contraseña cuando lo requieras sin depender de soporte técnico.
- **Canje de Promociones:** Tienes a la vista un carrusel cíclico de promociones de temporada (Ej: 2x1 los miércoles, Combo Estudiantil). Al seleccionar cualquiera, el sistema extraerá los beneficios y te los enlistará en detalle.

![Promociones y Perfil](./images/promocionesYeditarPerfil.png)

### Canal de Atención (Quejas, Solicitudes y Sugerencias)
Valoramos tu feedback. Mediante el módulo de solicitudes, puedes reportar incidentes, quejas sobre el servicio o solicitar cortesías de cumpleaños.

![Crear Solicitudes](./images/promociones_solicitudes.png)

Hemos optimizado el flujo: **ya no tienes que llenar tus datos personales**. El sistema reconocerá de forma inteligente que estás logueado y atará automáticamente tu queja o sugerencia a tu número telefónico y nombre. 

Posteriormente, con el botón **"Consultar Solicitud"**, podrás desplegar un historial completo que te indicará el estado interno (Pendiente, Procesado, Finalizado) de todos los reportes que hayas levantado históricamente.

![Consultar Solicitudes](./images/soliciudes.png)

---
*Fin de la guía técnica y operativa. Disfruta de CinemaUsac.*
