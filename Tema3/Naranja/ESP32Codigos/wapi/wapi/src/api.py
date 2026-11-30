import os
import requests
os.environ['REQUESTS_CA_BUNDLE'] = "C:\\Users\\hallo\\OneDrive\\Desktop\\cert\\rootCA.pem"


from bottle import post, request,run



@post('/guardar_temperatura') # or @route('/login', method='POST')
def guardar_temperatura():
    print(request.json)
    requests.post('https://134.209.61.183:6666/isensor', json=request.json)
    return {"R":200}


if __name__ == '__main__':
    run(host='0.0.0.0', port=8080, debug=True,server="waitress")