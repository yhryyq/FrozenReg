#!/bin/bash
source /opt/intel/bin/compilervars.sh intel64 
cd /usr/local/bin/variabilitywizard_ubuntu18_10
export QT_QPA_PLATFORM_PLUGIN_PATH=/usr/local/bin/variabilitywizard_ubuntu18_10/platforms
export LD_LIBRARY_PATH=/usr/local/bin/variabilitywizard_ubuntu18_10:/usr/local/bin/variabilitywizard_ubuntu18_10/platforms:/usr/local/bin/variabilitywizard_ubuntu18_10/lib:$LD_LIBRARY_PATH
/usr/local/bin/variabilitywizard_ubuntu18_10/VariabilityWizard

