#include "hal_data.h"

/***********************************************************************************************************************
 *                                                RUN MODE
 **********************************************************************************************************************/

/* Define macros used */
#define ETHER_PHY_SPEED_UNKNOWN              (0UL)
#define ETHER_PHY_SPEED_1000MBPS             (1UL)
#define ETHER_PHY_SGMII_LINK_NOT_OK          (0UL)
#define ETHER_PHY_SGMII_LINK_OK              (1UL)
#define ETHER_DELAY_TIME_1_MILLI_SEC         (1UL)
#define ETHER_DELAY_TIME_5_MILLI_SEC         (5UL)
#define ETHER_DELAY_TIME_50_MILLI_SEC        (50UL)
#define ETHER_DELAY_TIME_100_MICRO_SEC       (100UL)
#define ETH_PHY_SGMII_AN_GE_ABILITY       0x0080
#define ETH_PHY_SGMII_PRODUCT_ID          0x0018
#define ETH_PHY_SGMII_AN_PREFER_MASTER    0x0010

/* PHY Revisions */
#define ETH_PHY_SGMII_A2                  0x0003
#define ETH_PHY_SGMII_A1                  0x0002
#define ETH_PHY_SGMII_A0                  0x0001

/* Port Setting */
#define PTADDR                               (0xFFD90000UL)
#define REG_P(n)    (PTADDR + ((uint32_t) (n) * 0x40UL))

/******************************************************************************/
/* Write PHY SGMII                                                            */
/******************************************************************************/
void regWrite_SGMII (ether_phy_instance_ctrl_t * p_instance_ctrl, uint16_t devAddr, uint16_t regAddr, uint16_t data)
{
    R_ETHER_PHY_Write(p_instance_ctrl, 13, devAddr);
    R_ETHER_PHY_Write(p_instance_ctrl, 14, regAddr);
    R_ETHER_PHY_Write(p_instance_ctrl, 13, devAddr | 0x4000);
    R_ETHER_PHY_Write(p_instance_ctrl, 14, data);
}

/******************************************************************************/
/* Read PHY SGMII                                                             */
/******************************************************************************/
uint16_t regRead_SGMII (ether_phy_instance_ctrl_t * p_instance_ctrl, uint16_t devAddr, uint16_t regAddr)
{
    uint32_t LusPhySts;
    R_ETHER_PHY_Write(p_instance_ctrl, 13, devAddr);
    R_ETHER_PHY_Write(p_instance_ctrl, 14, regAddr);
    R_ETHER_PHY_Write(p_instance_ctrl, 13, devAddr | 0x4000);
    R_ETHER_PHY_Read(p_instance_ctrl, 14, &LusPhySts);

    return LusPhySts;
}

/******************************************************************************/
/* Get speed                                                                  */
/******************************************************************************/
uint16_t getSpeed (ether_phy_instance_ctrl_t * p_instance_ctrl)
{
    uint16_t regData;
    uint16_t speed = ETHER_PHY_SPEED_UNKNOWN;

    regData = regRead_SGMII(p_instance_ctrl, 7, 0x0200);

    if ((regData & 0x1000) == 0x1000)
    {
        regData = regRead_SGMII(p_instance_ctrl, 7, 0x801a);
        if ((regData & 0x4000) == 0x4000)
        {
            speed = ETHER_PHY_SPEED_1000MBPS;
        }
    }
    else
    {
        regData = regRead_SGMII(p_instance_ctrl, 1, 0x0834);
        if ((regData & 0x0001) == 0x0001)
        {
            speed = ETHER_PHY_SPEED_1000MBPS;
        }
    }

    return speed;
}

/******************************************************************************/
/* Get revision                                                               */
/******************************************************************************/
uint16_t getRevNum (ether_phy_instance_ctrl_t * p_instance_ctrl)
{
    uint16_t revData;

    revData = regRead_SGMII(p_instance_ctrl, 1, 0x0003);

    revData = (revData & 0x000F);

    return revData;
}

/******************************************************************************/
/* Get model number                                                           */
/******************************************************************************/
uint16_t getModelNum (ether_phy_instance_ctrl_t * p_instance_ctrl)
{
    uint16_t revData;

    revData = regRead_SGMII(p_instance_ctrl, 1, 0x0003);

    revData = ((revData & 0x03F0) >> 4);

    return revData;
}

/******************************************************************************/
/* Check SGMII link                                                           */
/******************************************************************************/
uint16_t checkSGMIILink (ether_phy_instance_ctrl_t * p_instance_ctrl)
{
    uint16_t regData;
    uint16_t isLinkup = ETHER_PHY_SGMII_LINK_NOT_OK;
    regData = regRead_SGMII(p_instance_ctrl, 4, 0x8011);
    regData = regRead_SGMII(p_instance_ctrl, 4, 0x8011);
    if ((regData & 0x0420) == 0x0420)
    {
        isLinkup = ETHER_PHY_SGMII_LINK_OK;
    }

    return isLinkup;
}

/******************************************************************************/
/* Check PCS link                                                             */
/******************************************************************************/
uint16_t checkPCSLink (ether_phy_instance_ctrl_t * p_instance_ctrl)
{
    uint16_t regData1, regData2 = 0;
    uint16_t isLinkup = ETHER_PHY_SGMII_LINK_NOT_OK;
    uint16_t speed    = getSpeed(p_instance_ctrl);

    if (speed == ETHER_PHY_SPEED_1000MBPS)
    {
        regData1 = regRead_SGMII(p_instance_ctrl, 3, 0x0901);
        regData1 = regRead_SGMII(p_instance_ctrl, 3, 0x0901);
        regData2 = regRead_SGMII(p_instance_ctrl, 7, 0x8001);

        /* Delay 5ms */
        R_BSP_SoftwareDelay(ETHER_DELAY_TIME_5_MILLI_SEC, BSP_DELAY_UNITS_MILLISECONDS);

        if (((regData1 & 0x0004) == 0x0004) && ((regData2 & 0x3000) == 0x3000))
        {
            isLinkup = ETHER_PHY_SGMII_LINK_OK;
        }
    }
    else
    {
        regData1 = regRead_SGMII(p_instance_ctrl, 3, 0x8108);
        regData2 = regRead_SGMII(p_instance_ctrl, 3, 0x8109);

         /* Delay 5ms */
        R_BSP_SoftwareDelay(ETHER_DELAY_TIME_5_MILLI_SEC, BSP_DELAY_UNITS_MILLISECONDS);

        if (((regData1 & 0x3000) == 0x3000) && ((regData2 & 0x0004) == 0x0004))
        {
            isLinkup = ETHER_PHY_SGMII_LINK_OK;
        }
    }

    return isLinkup;
}

/******************************************************************************/
/* Initialize PHY                                                             */
/******************************************************************************/
void ether_phy_1Gbps_initialize (ether_phy_instance_ctrl_t * p_instance_ctrl)
{
    uint16_t            regData;
    uint16_t            masterselect = 1;
    uint16_t            anAbility    = 0;
    uint16_t            revData      = 0;
    uint16_t            isPCSLink    = ETHER_PHY_SGMII_LINK_NOT_OK;
    uint16_t            isSGMIILink  = 0;
    volatile uint16_t * addr         = 0;
    volatile uint16_t   val          = 0;

    addr  = (volatile uint16_t *) REG_P(10);
    val   = *addr;
    val  |= 0x0200U;
    *addr = val;
    R_BSP_SoftwareDelay(ETHER_DELAY_TIME_100_MICRO_SEC, BSP_DELAY_UNITS_MICROSECONDS); /* 100us */

    if (0x0 != masterselect)
    {
        anAbility = ETH_PHY_SGMII_AN_PREFER_MASTER;
    }

    do
    {
        regData = getModelNum(p_instance_ctrl);
    } while (regData != ETH_PHY_SGMII_PRODUCT_ID);

    regWrite_SGMII(p_instance_ctrl, 1, 0x0900, 0x4000);
    regWrite_SGMII(p_instance_ctrl, 7, 0x0200, 0x0000);

    revData = getRevNum(p_instance_ctrl);

    switch (revData)
    {
        case ETH_PHY_SGMII_A2:
        case ETH_PHY_SGMII_A1:
        case ETH_PHY_SGMII_A0:
        {
            anAbility |= ETH_PHY_SGMII_AN_GE_ABILITY;

            regWrite_SGMII(p_instance_ctrl, 1, 0x0900, 0x4000);

            regData = regRead_SGMII(p_instance_ctrl, 1, 0x0834);
            regData = (regData & 0xFFF0) | 0x0001;

            regWrite_SGMII(p_instance_ctrl, 1, 0x0834, regData);
            regWrite_SGMII(p_instance_ctrl, 3, 0xFFE4, 0x07B5);
            regWrite_SGMII(p_instance_ctrl, 3, 0xFFE4, 0x06B6);

            /* Delay 5ms */
            R_BSP_SoftwareDelay(ETHER_DELAY_TIME_5_MILLI_SEC, BSP_DELAY_UNITS_MILLISECONDS);

            regWrite_SGMII(p_instance_ctrl, 3, 0xFFDE, 0x402F);
            regWrite_SGMII(p_instance_ctrl, 3, 0xFE2A, 0x3C3D);
            regWrite_SGMII(p_instance_ctrl, 7, 0x8032, 0x0064);
            regWrite_SGMII(p_instance_ctrl, 7, 0x8031, 0x0A01);
            regWrite_SGMII(p_instance_ctrl, 7, 0x8031, 0x0C01);
            regWrite_SGMII(p_instance_ctrl, 3, 0xFE0F, 0x0000);
            regWrite_SGMII(p_instance_ctrl, 3, 0x800C, 0x0000);
            regWrite_SGMII(p_instance_ctrl, 3, 0x801D, 0x0800);
            regWrite_SGMII(p_instance_ctrl, 3, 0xFC00, 0x01C0);
            regWrite_SGMII(p_instance_ctrl, 3, 0xFC17, 0x0425);
            regWrite_SGMII(p_instance_ctrl, 3, 0xFC94, 0x5470);
            regWrite_SGMII(p_instance_ctrl, 3, 0xFC95, 0x0055);
            regWrite_SGMII(p_instance_ctrl, 3, 0xFC19, 0x08D8);
            regWrite_SGMII(p_instance_ctrl, 3, 0xFC1a, 0x0110);
            regWrite_SGMII(p_instance_ctrl, 3, 0xFC1b, 0x0A10);
            regWrite_SGMII(p_instance_ctrl, 3, 0xFC3A, 0x2725);
            regWrite_SGMII(p_instance_ctrl, 3, 0xFC61, 0x2627);
            regWrite_SGMII(p_instance_ctrl, 3, 0xFC3B, 0x1612);
            regWrite_SGMII(p_instance_ctrl, 3, 0xFC62, 0x1C12);
            regWrite_SGMII(p_instance_ctrl, 3, 0xFC9D, 0x6367);
            regWrite_SGMII(p_instance_ctrl, 3, 0xFC9E, 0x8060);
            regWrite_SGMII(p_instance_ctrl, 3, 0xFC00, 0x01C8);
            regWrite_SGMII(p_instance_ctrl, 3, 0x8000, 0x0000);
            regWrite_SGMII(p_instance_ctrl, 3, 0x8016, 0x0011);
            regWrite_SGMII(p_instance_ctrl, 3, 0xFE02, 0x00C0);
            regWrite_SGMII(p_instance_ctrl, 3, 0xFFDB, 0x0010);
            regWrite_SGMII(p_instance_ctrl, 3, 0xFFF3, 0x0020);
            regWrite_SGMII(p_instance_ctrl, 3, 0xFE40, 0x00A6);
            regWrite_SGMII(p_instance_ctrl, 3, 0xFE60, 0x0000);
            regWrite_SGMII(p_instance_ctrl, 3, 0xFE04, 0x0008);
            regWrite_SGMII(p_instance_ctrl, 3, 0xFE2A, 0x3C3D);
            regWrite_SGMII(p_instance_ctrl, 3, 0xFE4B, 0x9334);
            regWrite_SGMII(p_instance_ctrl, 3, 0xFC10, 0xF600);
            regWrite_SGMII(p_instance_ctrl, 3, 0xFC11, 0x073D);
            regWrite_SGMII(p_instance_ctrl, 3, 0xFC12, 0x000D);
            regWrite_SGMII(p_instance_ctrl, 3, 0xFC13, 0x0010);
            regData = 0;
            regData = regRead_SGMII(p_instance_ctrl, 7, 0x8032);
            regWrite_SGMII(p_instance_ctrl, 7, 0x8032, regData | 0x0001);
            regWrite_SGMII(p_instance_ctrl, 7, 0x8031, 0x0013);
            regWrite_SGMII(p_instance_ctrl, 7, 0x8031, 0x0a13);

            regData = regRead_SGMII(p_instance_ctrl, 7, 0x8032);
            regData = (0xFC00 & regData) | 0x0012;
            regWrite_SGMII(p_instance_ctrl, 7, 0x8032, regData);
            regWrite_SGMII(p_instance_ctrl, 7, 0x8031, 0x0016);
            regWrite_SGMII(p_instance_ctrl, 7, 0x8031, 0x0a16);

            regData = regRead_SGMII(p_instance_ctrl, 7, 0x8032);
            regData = (0xFC00 & regData) | 0x64;
            regWrite_SGMII(p_instance_ctrl, 7, 0x8032, regData);
            regWrite_SGMII(p_instance_ctrl, 7, 0x8031, 0x0017);
            regWrite_SGMII(p_instance_ctrl, 7, 0x8031, 0x0a17);

            regWrite_SGMII(p_instance_ctrl, 3, 0x800C, 0x0008);
            regWrite_SGMII(p_instance_ctrl, 3, 0xFE04, 0x0016);
            break;
        }

        default:
        {
            break;
        }
    }

    switch (revData)
    {
        case ETH_PHY_SGMII_A2:
        {
            regWrite_SGMII(p_instance_ctrl, 3, 0xFDB8, 0x0000);
            regWrite_SGMII(p_instance_ctrl, 3, 0xFD3D, 0x0000);
            regWrite_SGMII(p_instance_ctrl, 1, 0x0902, 0x0002);

            break;
        }

        case ETH_PHY_SGMII_A1:
        {
            regWrite_SGMII(p_instance_ctrl, 3, 0xFDB8, 0x0001);
            regWrite_SGMII(p_instance_ctrl, 1, 0x0902, 0x06B0 | 0x0002);

            break;
        }

        case ETH_PHY_SGMII_A0:
        {
            regWrite_SGMII(p_instance_ctrl, 1, 0x0902, 0x06B0 | 0x0002);

            break;
        }

        default:
        {
            break;
        }
    }

    regWrite_SGMII(p_instance_ctrl, 7, 0x0203, anAbility);
    regWrite_SGMII(p_instance_ctrl, 3, 0xFFF3, 0x0024);

    regData = regRead_SGMII(p_instance_ctrl, 1, 0x0000);

    regWrite_SGMII(p_instance_ctrl, 1, 0x0000, regData | 0x0800);
    regWrite_SGMII(p_instance_ctrl, 3, 0xFFF3, 0x0020);
    regWrite_SGMII(p_instance_ctrl, 3, 0xFFE4, 0x000C);

    /* Delay 1ms */
    R_BSP_SoftwareDelay(ETHER_DELAY_TIME_1_MILLI_SEC, BSP_DELAY_UNITS_MILLISECONDS);


    regWrite_SGMII(p_instance_ctrl, 3, 0xFFE4, 0x06B6);
    regWrite_SGMII(p_instance_ctrl, 1, 0x0000, regData & 0xF7FF);

    /* Delay 1ms */
    R_BSP_SoftwareDelay(ETHER_DELAY_TIME_1_MILLI_SEC, BSP_DELAY_UNITS_MILLISECONDS);

    regWrite_SGMII(p_instance_ctrl, 3, 0xFC47, 0x0030);
    regWrite_SGMII(p_instance_ctrl, 3, 0xFC47, 0x0031);
    regWrite_SGMII(p_instance_ctrl, 3, 0xFC47, 0x0030);
    regWrite_SGMII(p_instance_ctrl, 3, 0xFC47, 0x0000);
    regWrite_SGMII(p_instance_ctrl, 3, 0xFC47, 0x0001);
    regWrite_SGMII(p_instance_ctrl, 3, 0xFC47, 0x0000);
    regWrite_SGMII(p_instance_ctrl, 3, 0x0900, 0x8000);
    regWrite_SGMII(p_instance_ctrl, 1, 0x0900, 0x0000);
    regWrite_SGMII(p_instance_ctrl, 3, 0xFFE4, 0x000C);
    regWrite_SGMII(p_instance_ctrl, 3, 0x0900, 0x8000);
    regWrite_SGMII(p_instance_ctrl, 3, 0xFA07, 0x0200);

    do
    {
        isPCSLink = checkPCSLink(p_instance_ctrl);
    } while (ETHER_PHY_SGMII_LINK_NOT_OK == isPCSLink);

    do
    {
        regWrite_SGMII(p_instance_ctrl, 4, 0x801A, 0x0002);
        regWrite_SGMII(p_instance_ctrl, 4, 0x8000, 0x9340);

        /* Delay time 50ms */
        R_BSP_SoftwareDelay(ETHER_DELAY_TIME_50_MILLI_SEC, BSP_DELAY_UNITS_MILLISECONDS);

        isSGMIILink = checkSGMIILink(p_instance_ctrl);
    } while (ETHER_PHY_SGMII_LINK_NOT_OK == isSGMIILink);
}                                      /* End of function ether_phy_1Gbps_initialize() */
