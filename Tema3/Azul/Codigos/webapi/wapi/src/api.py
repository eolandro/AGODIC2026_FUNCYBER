from bottle import post, request, run

@post('/guardarTemperatura') 
def guardarTemperatura():
    # Corregido: request.json
    print(request.json)
    return {"R": 200}

if __name__ == '__main__':
    run(host='0.0.0.0', port=8080, debug=True,server='waitress')
