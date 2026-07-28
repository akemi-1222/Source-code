using UnityEngine;
using UnityEngine.UI;

public class PlayerItem : MonoBehaviour
{
    [Header("UI")]
    [SerializeField]
    Text itemText;   // CanvasのText

    // 現在持っているオブジェクト数
    int itemCount = 0;

    void Start()
    {
        UpdateText();
    }

    // アイテムを追加
    public void AddItem()
    {
        itemCount++;
        UpdateText();
    }

    // アイテムを消費
    public bool UseItem()
    {
        if (itemCount <= 0)
            return false;

        itemCount--;
        UpdateText();
        return true;
    }

    // Text更新
    void UpdateText()
    {
        itemText.text = "Box : " + itemCount;
    }
}
