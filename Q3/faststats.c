// faststats.c
#define PY_SSIZE_T_CLEAN
#include <Python.h>
#include <numpy/arrayobject.h>   // requires numpy headers

static PyObject *
fast_mean_variance(PyObject *self, PyObject *args)
{
    PyObject *obj = NULL;
    if (!PyArg_ParseTuple(args, "O", &obj))
        return NULL;

    PyArrayObject *arr = (PyArrayObject *)PyArray_FROM_OTF(obj, NPY_DOUBLE, NPY_ARRAY_IN_ARRAY);
    if (arr == NULL)
        return NULL;

    npy_intp n = PyArray_SIZE(arr);
    if (n <= 1) {
        Py_DECREF(arr);
        return Py_BuildValue("(dd)", 0.0, 0.0);
    }

    double *data = (double *)PyArray_DATA(arr);
    double sum = 0.0;
    for (npy_intp i = 0; i < n; i++) {
        sum += data[i];
    }
    double mean = sum / n;

    double var = 0.0;
    for (npy_intp i = 0; i < n; i++) {
        double diff = data[i] - mean;
        var += diff * diff;
    }
    var /= (n - 1);   // sample variance

    Py_DECREF(arr);
    return Py_BuildValue("(dd)", mean, var);
}

static PyMethodDef FastStatsMethods[] = {
    {"mean_variance",  fast_mean_variance, METH_VARARGS,
     "Compute mean and sample variance of a 1D float array (very fast C version)."},
    {NULL, NULL, 0, NULL}        /* Sentinel */
};

static struct PyModuleDef faststatsmodule = {
    PyModuleDef_HEAD_INIT,
    "faststats",   /* name of module */
    NULL,          /* module documentation, may be NULL */
    -1,            /* size of per-interpreter state of the module,
                      or -1 if the module keeps state in global variables. */
    FastStatsMethods
};

PyMODINIT_FUNC
PyInit_faststats(void)
{
    PyObject *m;

    import_array();   // VERY IMPORTANT for NumPy C-API

    m = PyModule_Create(&faststatsmodule);
    if (m == NULL)
        return NULL;

    return m;
}