import qrcode
import argparse

parser = argparse.ArgumentParser(description='Genera un código QR en la terminal')
parser.add_argument('uri', help='Pega aquí la URI proporcionada por p.py')

args = parser.parse_args()

# Crear y configurar el QR
qr = qrcode.QRCode()
qr.add_data(args.uri)

# Imprimir directamente en la terminal
print("\nEscanea el siguiente código con tu aplicación de autenticación:\n")
qr.print_ascii()