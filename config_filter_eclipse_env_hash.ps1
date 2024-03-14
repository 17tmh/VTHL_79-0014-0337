# Configure filter eclipse_env_hash in local gitconfig. Check out via
# git config --edit --local
# Filter is used for file .settings/language.settings.xml via .gitattributes 
# Solution from https://www.eclipse.org/forums/index.php/t/1074031/

git config filter.eclipse_env_hash.clean 'sed ''s/env-hash="[-,0-9]*"/env-hash="-000000000000000000"/g'''
git config filter.eclipse_env_hash.smudge 'cat'