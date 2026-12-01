PYTHON = python
SCRIPTS_DIR = scripts

.PHONY: setup-py plots clean-plots

setup-py:
	$(PYTHON) -m pip install matplotlib numpy

plots:
	cd $(SCRIPTS_DIR) && $(PYTHON) plot_audio.py
	cd $(SCRIPTS_DIR) && $(PYTHON) plot_timing.py

clean-plots:
	del /Q docs\plots\*.png
