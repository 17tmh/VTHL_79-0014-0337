# Create a virtual environment named .venv using the built-in Python module 'venv'
& py -m venv .venv

# Activate the virtual environment by running the Activate.ps1 script located in the .venv/Scripts directory
& .venv/Scripts/Activate.ps1

# Install the pyserial package within the activated virtual environment using pip
& pip install pyserial

# Install the matplotlib package within the activated virtual environment using pip
& pip install matplotlib

# Note: Remember to deactivate the virtual environment when you're done using it by simply running
# deactivate

# To remove the virtual environment entirely (if needed), simply delete the .venv directory
# This will remove all installed packages and settings associated with the virtual environment
# For example:
# & rm -r .venv
