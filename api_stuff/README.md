# <--Creating Communication Dashboard between pi and pc-->
# Github linking
Navigate into your new folder
    cd path/to/your-folder
Initialize Git
    git init
Rename default branch to main (standard convention)
    git branch -M main
Link your local repo to the GitHub repository URL
    git remote add origin <repository-URL>
Create a file, commit, and push
    git add .
    git commit -m "Initial commit"
    git push -u origin main

# Installs
## On the pi (Ubuntu24.04 + ROS2 Jazzy base)
sudo apt update
sudo apt install python3-pip -y
pip install requests pyserial --break-system-packages
## On the pc ( WSL Ubuntu 24.04 + ROS2 Jazzy desktop)
sudo apt update
sudo apt install postgresql postgresql-contrib python3-pip libpq-dev -y
sudo service postgresql start
pip install fastapi uvicorn sqlmodel streamlit pandas requests psycopg2-binary --break-system-packages

Note: Using --break-system-packages for pip on linux works but ROS 2 Jazzy relies heavily on specific versions of Python libraries. If a library you install (like pandas or requests) updates a version that ROS was using, your ROS nodes might start throwing errors. If that happens, you'll have to manually uninstall the conflicting package.
