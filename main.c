#include <ApplicationServices/ApplicationServices.h>
#include <CoreFoundation/CoreFoundation.h>
#include <IOKit/hid/IOHIDManager.h>
#include <stdio.h>

static void enviar_comando_colchete(CGKeyCode tecla)
{
    CGEventRef apertar = CGEventCreateKeyboardEvent(NULL, tecla, true);
    CGEventRef soltar = CGEventCreateKeyboardEvent(NULL, tecla, false);

    if (apertar == NULL || soltar == NULL) {
        if (apertar != NULL) {
            CFRelease(apertar);
        }
        if (soltar != NULL) {
            CFRelease(soltar);
        }
        return;
    }

    CGEventSetFlags(apertar, kCGEventFlagMaskCommand);
    CGEventSetFlags(soltar, kCGEventFlagMaskCommand);
    CGEventPost(kCGHIDEventTap, apertar);
    CGEventPost(kCGHIDEventTap, soltar);
    CFRelease(apertar);
    CFRelease(soltar);
}

static void ao_receber_valor(void *contexto, IOReturn resultado, void *remetente,
                             IOHIDValueRef valor)
{
    (void)contexto;
    (void)resultado;
    (void)remetente;

    IOHIDElementRef elemento = IOHIDValueGetElement(valor);
    uint32_t pagina = IOHIDElementGetUsagePage(elemento);
    uint32_t uso = IOHIDElementGetUsage(elemento);
    CFIndex estado = IOHIDValueGetIntegerValue(valor);

    if (pagina != 12 || estado != 1) {
        return;
    }

    if (uso == 548) {
        enviar_comando_colchete(33);
    } else if (uso == 549) {
        enviar_comando_colchete(30);
    }
}

int main(void)
{
    IOHIDManagerRef gerenciador =
        IOHIDManagerCreate(kCFAllocatorDefault, kIOHIDOptionsTypeNone);

    if (gerenciador == NULL) {
        fprintf(stderr, "Nao foi possivel criar o gerenciador HID.\n");
        return 1;
    }

    CFMutableDictionaryRef filtro = CFDictionaryCreateMutable(
        kCFAllocatorDefault, 0, &kCFTypeDictionaryKeyCallBacks,
        &kCFTypeDictionaryValueCallBacks);
    int fabricante = 0x045e;
    int produto = 0x07b2;
    CFNumberRef numero_fabricante =
        CFNumberCreate(kCFAllocatorDefault, kCFNumberIntType, &fabricante);
    CFNumberRef numero_produto =
        CFNumberCreate(kCFAllocatorDefault, kCFNumberIntType, &produto);

    CFDictionarySetValue(filtro, CFSTR(kIOHIDVendorIDKey), numero_fabricante);
    CFDictionarySetValue(filtro, CFSTR(kIOHIDProductIDKey), numero_produto);
    IOHIDManagerSetDeviceMatching(gerenciador, filtro);
    IOHIDManagerRegisterInputValueCallback(gerenciador, ao_receber_valor, NULL);
    IOHIDManagerScheduleWithRunLoop(gerenciador, CFRunLoopGetCurrent(),
                                    kCFRunLoopDefaultMode);

    IOReturn aberto = IOHIDManagerOpen(gerenciador, kIOHIDOptionsTypeNone);
    printf("aberto=%d\n", aberto);
    fflush(stdout);

    if (aberto != kIOReturnSuccess) {
        CFRelease(numero_fabricante);
        CFRelease(numero_produto);
        CFRelease(filtro);
        CFRelease(gerenciador);
        return 1;
    }

    CFRunLoopRun();
    return 0;
}
