#!/usr/bin/env python

import argparse
import socket
import os
import sys
import time
import threading
import logging
import boto3
from botocore.exceptions import ClientError
# connect to a 



def upload_file_to_aws(filename):
    """Upload a file to an S3 bucket

    :param file_name: File to upload
    :param bucket: Bucket to upload to
    :param object_name: S3 object name. If not specified then file_name is used
    :return: True if file was uploaded, else False
    """

    # If S3 object_name was not specified, use file_name
    object_name = os.path.basename(filename)

    # Upload the file
    s3_client = boto3.client('s3')
    try:
        response = s3_client.upload_file(filename, "beast-bin", object_name)
    except ClientError as e:
        logging.error(e)
        return False
    return True



def main():
    """
    This function is the main function of the beast-to-file program

     Note:
        This will read in and process adsb data to files based on message type

    Args:
        input, port and output directory

    """


    parser = argparse.ArgumentParser(description="Read and process ADS-B data to files based on message type.")
    parser.add_argument("--input-ip", "-i", type=str, required=True, help="Input source IP (e.g., file path or network address)")
    parser.add_argument("--input-port", "-p", type=int, required=True, help="Input source Port (e.g., file path or network address)")
    parser.add_argument("--output-dir", "-o", type=str, required=True, help="Output directory for processed files")
    args = parser.parse_args()

    print(args.input_ip)
    print(args.input_port)
    print(args.output_dir)  

    # Connect to network connection for raw data
    s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    try:
        s.connect((args.input_ip, args.input_port))
    except (socket.gaierror, ConnectionRefusedError, TimeoutError, socket.error) as e:
        # this means could not connect
        print("There was an error connecting to ", args.input_ip, ":", args.input_port, "   error:", e)
        sys.exit()

    print("Successfully connected to ", args.input_ip, ":", args.input_port)

    while True:
        while not s:
            s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
            try:
                s.connect((args.input_ip, args.input_port))
            except (socket.gaierror, ConnectionRefusedError, TimeoutError, socket.error) as e:
                # this means could not connect
                print("There was an error connecting to ", args.input_ip, ":", args.input_port, " error:", e)
                sys.exit()

        while s:
            try:
                data = s.recv(1024)
            except (socket.gaierror, ConnectionRefusedError, TimeoutError, socket.error) as e:
                print("There was an error receiving data from ", args.input_ip, ":", args.input_port, " error:", e)
                s = None
                break
            if not data:
                print("No data received. Reconnecting...")
                s = None
                break
            else:
                # Process the received data
                hex_data = data.hex()
                if len(hex_data) < 2:
                    continue
                msg_type = hex_data[0:2]
                filename = os.path.join(args.output_dir, f"adsb_msg_type_{msg_type}.txt")
                try:
                    with open(filename, 'a') as f:
                        f.write(hex_data + '\n')
                    print(f"Wrote data to {filename}")
                    upload_success = upload_file_to_aws(filename)
                    if upload_success:
                        print(f"Uploaded {filename} to AWS S3 successfully.")
                    else:
                        print(f"Failed to upload {filename} to AWS S3.")
                except IOError as e:
                    print(f"Error writing to file {filename}: {e}")
            #if close filename
            #    threading.Thread(target=worker_function, args=("A",))

            
    return None


if __name__ == '__main__':
    main()