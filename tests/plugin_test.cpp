// Verifie le plugin complet (hors DAW) : pedale d'expression sur Distance, reprise de la main, presets, etat, ligne d'etat.
#include "../PluginProcessor.h"
#include "../PluginEditor.h"
#include <cstdio>
using namespace juce;
static int fails = 0;
static void check (bool ok, const String& t) { std::printf ("%s  %s\n", ok ? "ok   " : "ECHEC", t.toRawUTF8()); if (! ok) ++fails; }
static void pump (int ms) { MessageManager::getInstance()->runDispatchLoopUntil (ms); }
int main()
{
    ScopedJuceInitialiser_GUI init;
    InfiniteBowProcessor p; p.prepareToPlay (48000, 512);
    AudioBuffer<float> b (2, 512); double ph = 0;
    auto run = [&] (int cc, int val, int blocks)
    {
        double e = 0; int c = 0;
        for (int k = 0; k < blocks; ++k)
        {
            for (int i = 0; i < 512; ++i) { ph += 220.0 / 48000; float s = 0; for (int h = 1; h < 8; ++h) s += (float) std::sin (MathConstants<double>::twoPi * ph * h) / h; b.setSample (0, i, s * 0.12f); b.setSample (1, i, s * 0.12f); }
            MidiBuffer m; if (k == 0 && cc >= 0) m.addEvent (MidiMessage::controllerEvent (1, cc, val), 100);
            p.processBlock (b, m);
            if (k >= blocks / 2) { e += b.getRMSLevel (0, 0, 512); ++c; }
        }
        return Decibels::gainToDecibels (e / jmax (1, c));
    };
    auto dist = [&] { return p.apvts.getRawParameterValue ("distance")->load(); };
    check (std::abs (dist() - 0.7f) < 1e-4f, "distance par defaut = hauteur normale : " + p.apvts.getParameter ("distance")->getCurrentValueAsText());
    check (p.getParameters().getLast()->getName (30) == "Distance", "parametre ajoute en dernier (automations des projets gardees)");
    const double n0 = run (-1, 0, 200);
    p.learnTarget = InfiniteBowProcessor::learnDistance; run (11, 64, 2);
    check (p.ccMap[18].load() == 11, "MIDI Learn : CC 11 -> Distance");
    run (11, 2, 60); run (11, 116, 60);
    const double toeUp = run (11, 116, 300), toeDown = run (11, 2, 90);       // sans vider la file : comme un rendu hors ligne
    std::printf ("       normal %.1f dB | pedale 116 : %.1f dB | pedale 2 : %.1f dB\n", n0, toeUp, toeDown);
    check (toeUp < -70 && std::abs (toeDown - n0) < 1.0, "la pedale agit sans attendre le thread de la fenetre (rendu hors ligne), butees 2-116 exactes, sens inverse par defaut");
    pump (100); check (std::abs (dist() - 0.7f) < 1e-3f, "le parametre suit la pedale : " + p.apvts.getParameter ("distance")->getCurrentValueAsText());
    run (-1, 0, 4);
    p.apvts.getParameter ("distance")->setValueNotifyingHost (0.4f);
    check (run (-1, 0, 90) < n0 - 6.0, "un reglage a la souris reprend la main sur la pedale");
    p.pedalInvert = false; check (std::abs (run (11, 116, 90) - n0) < 1.0, "Invert pedal direction desactive : 116 = effet complet, 2.0 mm");
    pump (60); p.setCurrentProgram (2); run (-1, 0, 2);
    check (std::abs (dist() - 0.7f) < 1e-3f, "un preset d'usine ne deplace pas la distance pilotee par une pedale");
    MemoryBlock mb; p.getStateInformation (mb);
    InfiniteBowProcessor q; q.setStateInformation (mb.getData(), (int) mb.getSize());
    check (q.ccMap[18].load() == 11 && ! q.pedalInvert.load() && q.pedalMax.load() > 0.9f && q.apvts.getRawParameterValue ("distance")->load() > 0.69f, "projet enregistre / rouvert : CC, sens, course et distance gardes");
    {   // projet 3.3.3 : pas de parametre distance
        auto xml = AudioProcessor::getXmlFromBinary (mb.getData(), (int) mb.getSize());
        for (auto* e = xml->getFirstChildElement(); e != nullptr; e = e->getNextElement()) if (e->getStringAttribute ("id") == "distance") { xml->removeChildElement (e, true); break; }
        for (auto a : { "cc_distance", "pedalInvert", "pedalMin", "pedalMax" }) xml->removeAttribute (a);
        MemoryBlock old; AudioProcessor::copyXmlToBinary (*xml, old);
        InfiniteBowProcessor r; r.setStateInformation (old.getData(), (int) old.getSize());
        check (std::abs (r.apvts.getRawParameterValue ("distance")->load() - 0.7f) < 1e-4f && r.ccMap[18].load() < 0 && r.pedalInvert.load(), "ancien projet : distance normale (son inchange)");
    }
    {   // projet 3.4.0 enregistre au contact (1.0) : ramene a 2.0 mm, l'effet complet
        auto xml = AudioProcessor::getXmlFromBinary (mb.getData(), (int) mb.getSize());
        for (auto* e = xml->getFirstChildElement(); e != nullptr; e = e->getNextElement()) if (e->getStringAttribute ("id") == "distance") e->setAttribute ("value", 1.0);
        MemoryBlock old; AudioProcessor::copyXmlToBinary (*xml, old);
        InfiniteBowProcessor r; r.setStateInformation (old.getData(), (int) old.getSize());
        auto* d = r.apvts.getParameter ("distance");
        check (r.apvts.getRawParameterValue ("distance")->load() <= 0.7001f && d->getCurrentValueAsText() == "2.0 mm" && d->getText (1.0f, 20) == "2.0 mm", "projet 3.4.0 au contact : ramene a 2.0 mm, jamais plus pres");
    }
    // fenetre : preset -> nom affiche, pas de ligne d'etat ; reglage -> ligne d'etat ; dessin repete = identique
    std::unique_ptr<AudioProcessorEditor> ed (p.createEditor());
    auto* e = static_cast<InfiniteBowEditor*> (ed.get()); e->forceRenderScale (1.0f); pump (3200);
    auto top = [&] { auto im = ed->createComponentSnapshot (ed->getLocalBounds()); return im.getClippedImage (Rectangle<int> (roundToInt (203 * 0.55), roundToInt (432 * 0.55), roundToInt (767 * 0.55), roundToInt (36 * 0.55))).createCopy(); };
    auto diff = [] (const Image& a, const Image& c) { double d = 0; for (int y = 0; y < a.getHeight(); ++y) for (int x = 0; x < a.getWidth(); ++x) d += std::abs (a.getPixelAt (x, y).getBrightness() - c.getPixelAt (x, y).getBrightness()); return d; };
    p.setCurrentProgram (4); pump (120); const auto afterPreset = top(); pump (3000); const auto rest = top();
    check (diff (afterPreset, rest) < 0.5, "changement de preset : nom affiche tout de suite, sans ligne d'etat");
    p.apvts.getParameter ("tone")->setValueNotifyingHost (0.33f); pump (120); check (diff (top(), rest) > 20, "reglage : ligne d'etat");
    pump (3300); check (diff (top(), rest) < 0.5, "la barre de presets revient");
    std::printf ("%d echec(s)\n", fails); return fails;
}
