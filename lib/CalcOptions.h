#ifndef CALCOPTIONS_H
#define CALCOPTIONS_H

#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

extern const std::pair<std::string, std::string> calc_forced;
extern const std::pair<std::string, std::string> cant_calc;
extern const std::pair<std::string, std::string> reference_origin_string;
extern const std::pair<std::string, std::string> reference_centroid_string;

inline const char* computable_w[17] = {"w000", "w100", "w200", "w300", "w010", "w110", "w210", "w310", "w020",
                                       "w120", "w220", "w320", "w102", "w202", "w103", "w104", "msm"};

/** Configuration for which Minkowski functionals to compute and their per-label surface status. */
class CalcOptions
{
public:
    CalcOptions()
    {
        reference_origin = true;
        for (int i = 0; i < 17; i++)
            compute[computable_w[i]] = false;
        for (int i = 0; i < 17; i++)
            force[computable_w[i]] = false;
        allowed_to_calc["w000"] = 0;
        allowed_to_calc["w100"] = 2;
        allowed_to_calc["w200"] = 1;
        allowed_to_calc["w300"] = 1;
        allowed_to_calc["w010"] = 0;
        allowed_to_calc["w110"] = 2;
        allowed_to_calc["w210"] = 1;
        allowed_to_calc["w310"] = 1;
        allowed_to_calc["w020"] = 0;
        allowed_to_calc["w120"] = 2;
        allowed_to_calc["w220"] = 1;
        allowed_to_calc["w320"] = 1;
        allowed_to_calc["w102"] = 2;
        allowed_to_calc["w104"] = 2;
        allowed_to_calc["w202"] = 1;
        allowed_to_calc["w103"] = 2;
        allowed_to_calc["w104"] = 2;
        allowed_to_calc["msm"] = 2;
    }

    bool reference_origin;
    std::string infilename;
    std::string outfoldername;

    void set_compute(std::string w, bool status)
    {
        if (w_computable(w) == true)
            compute[w] = status;
        else
            throw std::runtime_error("I don't know \"" + w + "\"");
    }

    void set_force(std::string w, bool status)
    {
        if (w_computable(w) == true)
            force[w] = status;
        else
            throw std::runtime_error("I don't know \"" + w + "\"");
    }

    bool get_compute(std::string w) const
    {
        std::map<std::string, bool>::const_iterator it;
        it = compute.find(w);
        if (it == compute.end())
            throw std::runtime_error("compute status \"" + w +
                                     "\" requested, which I have no clue about. This is a bug in Karambola.");
        return it->second;
    }

    bool get_force(std::string w) const
    {
        std::map<std::string, bool>::const_iterator it;
        it = force.find(w);
        if (it == force.end())
            throw std::runtime_error("force status \"" + w +
                                     "\" requested, which I have no clue about. This is a bug in Karambola.");
        return it->second;
    }

    int get_allowed_to_calc(std::string w) const
    {
        std::map<std::string, int>::const_iterator it;
        it = allowed_to_calc.find(w);
        if (it == allowed_to_calc.end())
            throw std::runtime_error("allowed_to_calc status \"" + w +
                                     "\" requested, which I have no clue about. This is a bug in Karambola.");
        return it->second;
    }

    bool labels_set;

    int get_label_closed_status(int label) const
    {
        std::map<int, int>::const_iterator it;
        it = labeled_surfaces_closed.find(label);
        if (it == labeled_surfaces_closed.end())
            throw std::runtime_error("label " + std::to_string(label) +
                                     " requested, which I have no clue about. This is a bug in Karambola.");
        return it->second;
    }

    void create_label(int label, int status)
    {
        labeled_surfaces_closed[label] = status;
    }

    std::map<int, int> labeled_surfaces_closed;

    bool periodic;
    bool voxel_hits_bondary;

private:
    bool w_computable(std::string w)
    {
        for (int i = 0; i < 17; i++)
        {
            if (w == computable_w[i])
                return true;
        }
        return false;
    }
    std::map<std::string, bool> compute;
    std::map<std::string, bool> force;
    std::map<std::string, int> allowed_to_calc;
    CalcOptions(const CalcOptions&) = delete;
};

#endif
