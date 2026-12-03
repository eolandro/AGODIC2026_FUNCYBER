"""
Este programa tiene como objetivo agregar nuevos usuarios a la base de datos.

permitiendo lo siguiente:
* Agregar nombre
* Agregar contraseña
* Generar semilla para auth 

"""

import argparse
import sqlite3
import bcrypt
import pyotp
from pathlib import Path 
from getpass import getpass

parser = argparse.ArgumentParser(
	prog = 'registrausuario',
	description = 'Agrega usuarios a una base de datos',
	epilog = 'Fundamentos de cyber'
)
parser.add_argument('basededatos', type = Path)

def registrarusuario(rutaDB):
	con =sqlite3.connect(str(rutaDB.resolve()))
	NoEmpleado = input("Numero de empleado: ")
	Nombre = input("Nombre del empleado: ")
	PWD = getpass("Contraseña")
	bPWD = PWD.encode('utf-8')
	salt = bcrypt.gensalt()
	HASH = bcrypt.hashpw(bPWD, salt).decode()
	Semilla = pyotp.random_base32()
	SQL = "insert into usuarios values(NULL,?,?,?,?)"
	cur = con.cursor()
	cur.execute(SQL,[NoEmpleado, Nombre, HASH, Semilla])
	con.commit()
	URI = pyotp.totp.TOTP(Semilla).provisioning_uri(name='usuario@correo.com', issuer_name='Asistencia App')
	print(URI)
	con.close()
	print("Registrado :p")	



if __name__ == "__main__":
	Argumentos = parser.parse_args()
	if Argumentos.basededatos.exists():
		print("Se encontró la base de datos")
		registrarusuario(Argumentos.basededatos)
	else:
		print("No se encontro la base de datos")
