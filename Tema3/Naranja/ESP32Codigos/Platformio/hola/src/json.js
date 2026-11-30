var url = '/guardar_temperatura';

// El objeto JSON que quieres enviar
var datos = {
  E: 'Naranja',
  T: '25.5'
};

fetch(url, {
  method: 'POST',
  headers: {
    'Content-Type': 'application/json' // Le indica al servidor que enviamos un JSON
  },
  body: JSON.stringify(datos) // Convierte el objeto de JavaScript a una cadena JSON
})
  .then(respuesta => {
    if (!respuesta.ok) {
      throw new Error(`HTTP error! estado: ${respuesta.status}`);
    }
    return respuesta.json(); // Parsea la respuesta si el servidor devuelve JSON
  })
  .then(datosRespuesta => {
    console.log('Contenido de la respuesta:', datosRespuesta);
  })
  .catch(error => {
    console.error('Hubo un problema con la petición:', error);
  });