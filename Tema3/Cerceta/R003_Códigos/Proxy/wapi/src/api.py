import os
import requests

os.environ['REQUESTS_CA_BUNDLE'] = r'C:\Users\andys\OneDrive\Documentos\MATERIA 7MO SEMESTRE\Ciberseguridad\unstable\cert\rootCA.pem'

from bottle import post, request, run, response  # pyright: ignore[reportMissingImports]

SERVIDOR_URL = 'https://64.177.83.104:6666/isensor'


@post('/guardarTemperatura')
def guardarTemperatura():
    data = request.json
    print("Recibido del ESP32:", data)

    if not data or "temperatura" not in data:
        response.status = 400
        return {"R": 400}

    # Se convierte al formato que espera el servidor (2 valores)
    payload = {
        "sensor": "DS18B20",
        "valor": data["temperatura"]
    }

    try:
        r = requests.post(SERVIDOR_URL, json=payload, timeout=10)
        print("Respuesta del servidor:", r.status_code, r.text)
        return {"R": r.status_code}
    except Exception as e:
        print("Error al reenviar al servidor:", e)
        response.status = 502
        return {"R": 502}


if __name__ == '__main__':
    run(host='0.0.0.0', port=8080, debug=True, server="waitress")
