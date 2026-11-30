import os
import requests
os.environ['REQUESTS_CA_BUNDLE'] = 'C:\\Users\\herna\\Desktop\\key\\rootCA.pem'

from bottle import post, request, run

@post('/guardarTemperatura') # or @route('/login', method='POST')
def guardarTemperatura():
	print(request.json)
	requests.post('https://64.23.150.137:6666/isensor', json=request.json)
	return {"R":200}

if __name__ == '__main__':
	run(
		host = '0.0.0.0', port = 8080,
		debug = True, server = "waitress"
	)
