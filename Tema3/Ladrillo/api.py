import os
import requests
os.environ['REQUESTS_CA_BUNDLE'] = 'C:/Users/luisc/OneDrive/Doc\
umentos/api/cert/rootCA.pem'
from bottle import post, request, run 

@post('/guardarTemperatura')
def guardarTemperatura():
    print(request.json)
    requests.post('https://159.65.79.120:6666/isensor', json=request.json)
    return {"R": 200}

if __name__ == "__main__":
    run(host='0.0.0.0', port=8080, debug=True, server="waitress")