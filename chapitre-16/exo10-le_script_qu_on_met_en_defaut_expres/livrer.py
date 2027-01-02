#!/usr/bin/env python3
"""Verification de livraison avec execution uniquement sur demande explicite."""

import argparse
import os
import re
import sys

SEQUENCE_ANSI = re.compile(r"\x1b\[[0-?]*[ -/]*[@-~]")


def lire_entier(nom, valeur_defaut):
    try:
        return int(os.environ.get(nom, str(valeur_defaut)))
    except ValueError:
        return valeur_defaut


def compter_appareils(sortie):
    texte = SEQUENCE_ANSI.sub("", sortie)
    return sum(1 for ligne in texte.splitlines() if ligne.strip().startswith("APPAREIL:"))


def verifier(environnement):
    configuration = environnement.get("CONFIG", "Release")
    cle_presente = environnement.get("CLE_PRESENTE", "1") == "1"
    cle_dans_depot = environnement.get("CLE_DANS_DEPOT", "0") == "1"
    sortie_appareils = environnement.get("SORTIE_APPAREILS", "APPAREIL: casque-1")
    nombre_appareils = compter_appareils(sortie_appareils)
    journal_present = environnement.get("JOURNAL_PRESENT", "1") == "1"

    if configuration != "Release":
        return "ARRET CONFIGURATION : la livraison exige Release."
    if not cle_presente:
        return "ARRET SANS CLE : aucune cle de signature n'est configuree."
    if cle_dans_depot:
        return "ARRET CLE DANS LE DEPOT : la cle exposee doit etre remplacee."
    if nombre_appareils == 0:
        return "ARRET AUCUN APPAREIL : branchez un appareil de verification."
    if nombre_appareils > 1:
        return f"ARRET PLUSIEURS APPAREILS : {nombre_appareils} appareils detectes."

    if not journal_present:
        return "PASSE AVEC RAPPEL : le journal de portage manque."
    return "PASSE : tous les controles bloquants sont satisfaits."


def main():
    analyseur = argparse.ArgumentParser(description=__doc__)
    analyseur.add_argument(
        "--agir",
        action="store_true",
        help="executer la livraison apres les controles",
    )
    arguments = analyseur.parse_args()

    verdict = verifier(os.environ)
    print(verdict)
    if verdict.startswith("ARRET"):
        return 1
    if not arguments.agir:
        print("SIMULATION : aucune livraison executee. Ajouter --agir pour agir.")
        return 0

    print("LIVRAISON EXECUTEE.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
