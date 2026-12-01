import os
import requests

os.environ['REQUESTS_CA_BUNDLE'] = r'D:\Certificado\rootCA.pem'

from bottle import post, request, run

@post('/guardarTemperatura')
def guardar_temperatura():
    print(request.json)

    try:
        r = requests.post(
            'https://178.128.190.120:6666/isensor',
            json=request.json,
            timeout=10
        )

        r.raise_for_status()

        respuesta = r.json()

        if respuesta.get("R") != "200":
            return {"R": 500, "mensaje": "Error al guardar los datos"}

        return {"R": 200}

    except requests.RequestException as e:
        print("Error al comunicarse con el servidor:", e)
        return {"R": 500, "mensaje": "Error de comunicación"}

if __name__ == '__main__':
    run(
        host='0.0.0.0', port=8080,
        debug=True, server="waitress"
    )