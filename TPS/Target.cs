using UnityEngine;

public class Target : MonoBehaviour
{
    // Start is called once before the first execution of Update after the MonoBehaviour is created
    void Start()
    {
        
    }

    // Update is called once per frame
    void Update()
    {
        
    }

    //当り判定の処理
    private void OnCollisionEnter(Collision collision)
    {
        //ぶつかった相手が弾か判定
        if (collision.gameObject.CompareTag("Bullet"))
        {

            //ぶつかった（球）を消す
            Destroy(collision.gameObject);

            //ぶつかられた自分自身（的）を消す
            Destroy(gameObject);
        }
    }
}
